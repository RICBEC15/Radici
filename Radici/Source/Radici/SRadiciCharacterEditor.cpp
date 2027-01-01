#include "SRadiciCharacterEditor.h"

#include "RadiciCharacterEditorState.h"

#include "InputCoreTypes.h"
#include "Styling/CoreStyle.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Input/SCheckBox.h"
#include "Widgets/Input/SEditableTextBox.h"
#include "Widgets/Input/SSlider.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SNullWidget.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Text/STextBlock.h"

#include <string>

namespace RadiciEditorLook
{
	constexpr float PanelWidth = 400.0f;  // Slate units

	const FLinearColor TextColor(0.93f, 0.92f, 0.89f);
	const FLinearColor DimColor(0.58f, 0.59f, 0.61f);
	const FLinearColor AccentColor(0.91f, 0.67f, 0.36f);
	const FLinearColor AlertColor(1.0f, 0.56f, 0.38f);
	const FLinearColor ButtonColor(0.17f, 0.18f, 0.20f);
	const FLinearColor SelectedColor(0.60f, 0.40f, 0.17f);
	const FLinearColor SliderBarColor(0.34f, 0.35f, 0.37f);
	const FLinearColor SliderHandleColor(0.95f, 0.78f, 0.52f);

	inline FSlateFontInfo Font(float Size, bool bBold = false)
	{
		return FCoreStyle::GetDefaultFontStyle(bBold ? TEXT("Bold") : TEXT("Regular"), Size);
	}
}

namespace
{
	FText Utf8ToText(const std::string& Utf8)
	{
		return FText::FromString(FString(UTF8_TO_TCHAR(Utf8.c_str())));
	}

	/** The part of the screen left of the panel: mouse drags turn the body, the wheel zooms. */
	class SRadiciOrbitArea : public SCompoundWidget
	{
	public:
		SLATE_BEGIN_ARGS(SRadiciOrbitArea) {}
			SLATE_ARGUMENT(TSharedPtr<FRadiciCharacterEditorState>, State)
		SLATE_END_ARGS()

		void Construct(const FArguments& InArgs)
		{
			State = InArgs._State;
		}

		virtual FReply OnMouseButtonDown(const FGeometry& /*MyGeometry*/, const FPointerEvent& MouseEvent) override
		{
			const FKey Button = MouseEvent.GetEffectingButton();
			if (Button == EKeys::LeftMouseButton || Button == EKeys::RightMouseButton)
			{
				return FReply::Handled().CaptureMouse(SharedThis(this));
			}
			return FReply::Unhandled();
		}

		virtual FReply OnMouseButtonUp(const FGeometry& /*MyGeometry*/, const FPointerEvent& /*MouseEvent*/) override
		{
			if (HasMouseCapture())
			{
				return FReply::Handled().ReleaseMouseCapture();
			}
			return FReply::Unhandled();
		}

		virtual FReply OnMouseMove(const FGeometry& /*MyGeometry*/, const FPointerEvent& MouseEvent) override
		{
			if (!HasMouseCapture() || !State.IsValid())
			{
				return FReply::Unhandled();
			}
			const FVector2D Drag = MouseEvent.GetCursorDelta();
			State->Turn(static_cast<float>(Drag.X), static_cast<float>(Drag.Y));
			return FReply::Handled();
		}

		virtual FReply OnMouseWheel(const FGeometry& /*MyGeometry*/, const FPointerEvent& MouseEvent) override
		{
			if (!State.IsValid())
			{
				return FReply::Unhandled();
			}
			State->AddZoom(MouseEvent.GetWheelDelta());
			return FReply::Handled();
		}

		virtual FCursorReply OnCursorQuery(const FGeometry& /*MyGeometry*/, const FPointerEvent& /*CursorEvent*/) const override
		{
			return FCursorReply::Cursor(HasMouseCapture() ? EMouseCursor::GrabHandClosed : EMouseCursor::GrabHand);
		}

	private:
		TSharedPtr<FRadiciCharacterEditorState> State;
	};
}

void SRadiciCharacterEditor::Construct(const FArguments& InArgs)
{
	State = InArgs._State;
	OnQuit = InArgs._OnQuit;
	OnPlayStory = InArgs._OnPlayStory;
	StatusText = InArgs._Message;
	const bool bReady = State.IsValid() && State->IsLoaded();

	// Flat buttons: the brushes are shades of white, and each button tints them with its own color.
	FlatButtonStyle.SetNormal(FSlateColorBrush(FLinearColor(0.80f, 0.80f, 0.80f)));
	FlatButtonStyle.SetHovered(FSlateColorBrush(FLinearColor(1.0f, 1.0f, 1.0f)));
	FlatButtonStyle.SetPressed(FSlateColorBrush(FLinearColor(0.62f, 0.62f, 0.62f)));
	FlatButtonStyle.SetDisabled(FSlateColorBrush(FLinearColor(0.45f, 0.45f, 0.45f)));
	FlatButtonStyle.SetNormalPadding(FMargin(0.0f));
	FlatButtonStyle.SetPressedPadding(FMargin(0.0f));

	const TSharedRef<SHorizontalBox> CharacterRow = SNew(SHorizontalBox);
	const TSharedRef<SScrollBox> SliderList = SNew(SScrollBox);
	if (bReady)
	{
		for (int32 Which = 0; Which < State->NumCharacters(); ++Which)
		{
			CharacterRow->AddSlot()
			.FillWidth(1.0f)
			.Padding(FMargin(Which == 0 ? 0.0f : 6.0f, 0.0f, 0.0f, 0.0f))
			[
				MakeCharacterButton(Which)
			];
		}

		const radici::character::ParamTable& Table = State->Table();
		for (int32 GroupIndex = 0; GroupIndex < static_cast<int32>(Table.groups.size()); ++GroupIndex)
		{
			SliderList->AddSlot()
			.Padding(FMargin(0.0f, 14.0f, 8.0f, 4.0f))
			[
				SNew(STextBlock)
				.Text(Utf8ToText(Table.groups[static_cast<size_t>(GroupIndex)].label))
				.Font(RadiciEditorLook::Font(11.0f, true))
				.ColorAndOpacity(FSlateColor(RadiciEditorLook::AccentColor))
				.Visibility_Lambda([this, GroupIndex]()
				{
					return State->IsGroupUsed(GroupIndex) ? EVisibility::Visible : EVisibility::Collapsed;
				})
			];
			const std::string& GroupId = Table.groups[static_cast<size_t>(GroupIndex)].id;
			for (int32 SliderIndex = 0; SliderIndex < static_cast<int32>(Table.sliders.size()); ++SliderIndex)
			{
				if (Table.sliders[static_cast<size_t>(SliderIndex)].group != GroupId)
				{
					continue;
				}
				SliderList->AddSlot()
				.Padding(FMargin(0.0f, 3.0f, 8.0f, 3.0f))
				[
					MakeSliderRow(SliderIndex)
				];
			}
		}
	}

	// Once the story has started, creation is over: the sliders stay visible but can't be changed.
	SliderList->SetEnabled(TAttribute<bool>::CreateLambda([this]() { return State.IsValid() && !State->IsStoryStarted(); }));

	ChildSlot
	[
		SNew(SHorizontalBox)

		// The panel.
		+ SHorizontalBox::Slot()
		.AutoWidth()
		[
			SNew(SBox)
			.WidthOverride(RadiciEditorLook::PanelWidth)
			[
				SNew(SBorder)
				.BorderImage(&PanelBrush)
				.Padding(FMargin(20.0f, 18.0f, 12.0f, 16.0f))
				[
					SNew(SVerticalBox)

					+ SVerticalBox::Slot()
					.AutoHeight()
					[
						SNew(SHorizontalBox)
						+ SHorizontalBox::Slot()
						.FillWidth(1.0f)
						.VAlign(VAlign_Center)
						[
							SNew(STextBlock)
							.Text(FText::FromString(TEXT("Character editor")))
							.Font(RadiciEditorLook::Font(18.0f, true))
							.ColorAndOpacity(FSlateColor(RadiciEditorLook::TextColor))
						]
						+ SHorizontalBox::Slot()
						.AutoWidth()
						.VAlign(VAlign_Center)
						.Padding(FMargin(0.0f, 0.0f, 8.0f, 0.0f))
						[
							MakeButton(FText::FromString(TEXT("Quit")), [this]() { OnQuit.ExecuteIfBound(); })
						]
					]

					+ SVerticalBox::Slot()
					.AutoHeight()
					.Padding(FMargin(0.0f, 2.0f, 0.0f, 14.0f))
					[
						SNew(STextBlock)
						.Text(FText::FromString(TEXT("RADICI")))
						.Font(RadiciEditorLook::Font(9.0f, true))
						.ColorAndOpacity(FSlateColor(RadiciEditorLook::DimColor))
					]

					+ SVerticalBox::Slot()
					.AutoHeight()
					.Padding(FMargin(0.0f, 0.0f, 8.0f, 0.0f))
					[
						CharacterRow
					]

					+ SVerticalBox::Slot()
					.AutoHeight()
					.Padding(FMargin(0.0f, 12.0f, 8.0f, 0.0f))
					[
						SNew(SHorizontalBox)
						+ SHorizontalBox::Slot()
						.AutoWidth()
						.VAlign(VAlign_Center)
						.Padding(FMargin(0.0f, 0.0f, 10.0f, 0.0f))
						[
							SNew(STextBlock)
							.Text(FText::FromString(TEXT("Name")))
							.Font(RadiciEditorLook::Font(10.0f))
							.ColorAndOpacity(FSlateColor(RadiciEditorLook::DimColor))
						]
						+ SHorizontalBox::Slot()
						.FillWidth(1.0f)
						[
							SAssignNew(NameBox, SEditableTextBox)
							.Font(RadiciEditorLook::Font(11.0f))
							.HintText(FText::FromString(TEXT("Give a name")))
							.IsEnabled(bReady)
							.OnTextChanged_Lambda([this](const FText& NewText)
							{
								if (State.IsValid())
								{
									State->SetName(NewText.ToString());
								}
							})
						]
					]

					+ SVerticalBox::Slot()
					.FillHeight(1.0f)
					.Padding(FMargin(0.0f, 6.0f, 0.0f, 0.0f))
					[
						SliderList
					]

					+ SVerticalBox::Slot()
					.AutoHeight()
					.Padding(FMargin(0.0f, 12.0f, 8.0f, 0.0f))
					[
						SNew(SHorizontalBox)
						+ SHorizontalBox::Slot()
						.FillWidth(1.0f)
						.Padding(FMargin(0.0f, 0.0f, 4.0f, 0.0f))
						[
							MakeButton(FText::FromString(TEXT("Randomize")), [this]()
							{
								State->Randomize();
								StatusText = FText::GetEmpty();
							}, bReady)
						]
						+ SHorizontalBox::Slot()
						.FillWidth(1.0f)
						.Padding(FMargin(4.0f, 0.0f, 4.0f, 0.0f))
						[
							MakeButton(FText::FromString(TEXT("Reset")), [this]()
							{
								State->ResetToDefaults();
								StatusText = FText::GetEmpty();
							}, bReady)
						]
						+ SHorizontalBox::Slot()
						.FillWidth(1.0f)
						.Padding(FMargin(4.0f, 0.0f, 4.0f, 0.0f))
						[
							MakeButton(FText::FromString(TEXT("Save")), [this]()
							{
								FText Outcome;
								State->Save(Outcome);
								StatusText = Outcome;
							}, bReady)
						]
						+ SHorizontalBox::Slot()
						.FillWidth(1.0f)
						.Padding(FMargin(4.0f, 0.0f, 0.0f, 0.0f))
						[
							MakeButton(FText::FromString(TEXT("Load")), [this]()
							{
								FText Outcome;
								if (State->LoadSaved(Outcome))
								{
									RefreshName();
								}
								StatusText = Outcome;
							}, bReady)
						]
					]

					+ SVerticalBox::Slot()
					.AutoHeight()
					.Padding(FMargin(0.0f, 8.0f, 8.0f, 0.0f))
					[
						MakeButton(FText::FromString(TEXT("Start story")), [this]()
						{
							FText Outcome;
							State->StartStory(Outcome);
							StatusText = Outcome;
						}, bReady)
					]

					+ SVerticalBox::Slot()
					.AutoHeight()
					.Padding(FMargin(0.0f, 10.0f, 8.0f, 0.0f))
					[
						MakeContentRow()
					]

					+ SVerticalBox::Slot()
					.AutoHeight()
					.Padding(FMargin(0.0f, 10.0f, 8.0f, 0.0f))
					[
						SNew(STextBlock)
						.Text_Lambda([this]() { return StatusText; })
						.Visibility_Lambda([this]() { return StatusText.IsEmpty() ? EVisibility::Collapsed : EVisibility::Visible; })
						.AutoWrapText(true)
						.Font(RadiciEditorLook::Font(9.0f))
						.ColorAndOpacity(FSlateColor(RadiciEditorLook::TextColor))
					]

					+ SVerticalBox::Slot()
					.AutoHeight()
					.Padding(FMargin(0.0f, 8.0f, 8.0f, 0.0f))
					[
						SNew(STextBlock)
						.Text_Lambda([this]() { return State.IsValid() ? State->ProportionText() : FText::GetEmpty(); })
						.AutoWrapText(true)
						.Font(RadiciEditorLook::Font(9.0f))
						.ColorAndOpacity(FSlateColor(RadiciEditorLook::DimColor))
					]

					+ SVerticalBox::Slot()
					.AutoHeight()
					.Padding(FMargin(0.0f, 6.0f, 8.0f, 0.0f))
					[
						SNew(STextBlock)
						.Text(FText::FromString(TEXT("Made from a photo: this character never takes part in intimate scenes and can't be shared.")))
						.Visibility_Lambda([this]() { return State.IsValid() && State->IsFromPhoto() ? EVisibility::Visible : EVisibility::Collapsed; })
						.AutoWrapText(true)
						.Font(RadiciEditorLook::Font(9.0f, true))
						.ColorAndOpacity(FSlateColor(RadiciEditorLook::AlertColor))
					]

					+ SVerticalBox::Slot()
					.AutoHeight()
					.Padding(FMargin(0.0f, 6.0f, 8.0f, 0.0f))
					[
						SNew(STextBlock)
						.Text(FText::FromString(TEXT("Placeholder body: the sculpted base bodies, skin, eyes and hair will replace it. The sliders, presets and adult-only limits stay.")))
						.AutoWrapText(true)
						.Font(RadiciEditorLook::Font(8.0f))
						.ColorAndOpacity(FSlateColor(RadiciEditorLook::DimColor))
					]
				]
			]
		]

		// The stage, seen through the rest of the screen.
		+ SHorizontalBox::Slot()
		.FillWidth(1.0f)
		[
			SNew(SOverlay)
			+ SOverlay::Slot()
			[
				SNew(SRadiciOrbitArea)
				.State(State)
			]
			+ SOverlay::Slot()
			.HAlign(HAlign_Center)
			.VAlign(VAlign_Center)
			[
				MakeStoryCard()
			]
			+ SOverlay::Slot()
			.HAlign(HAlign_Right)
			.VAlign(VAlign_Bottom)
			.Padding(FMargin(16.0f))
			[
				SNew(SVerticalBox)
				+ SVerticalBox::Slot()
				.AutoHeight()
				.HAlign(HAlign_Right)
				[
					SNew(SHorizontalBox)
					+ SHorizontalBox::Slot()
					.AutoWidth()
					.Padding(FMargin(0.0f, 0.0f, 6.0f, 0.0f))
					[
						MakeButton(FText::FromString(TEXT("Whole body")), [this]() { if (State.IsValid()) { State->SetZoom(0.0f); } })
					]
					+ SHorizontalBox::Slot()
					.AutoWidth()
					[
						MakeButton(FText::FromString(TEXT("Face")), [this]() { if (State.IsValid()) { State->SetZoom(1.0f); } })
					]
				]
				+ SVerticalBox::Slot()
				.AutoHeight()
				.HAlign(HAlign_Right)
				.Padding(FMargin(0.0f, 8.0f, 0.0f, 0.0f))
				[
					SNew(STextBlock)
					.Text(FText::FromString(TEXT("Drag to turn the body and tilt the view. Mouse wheel to zoom.")))
					.Visibility(EVisibility::HitTestInvisible)
					.Font(RadiciEditorLook::Font(9.0f))
					.ColorAndOpacity(FSlateColor(RadiciEditorLook::DimColor))
				]
			]
		]
	];

	RefreshName();
}

void SRadiciCharacterEditor::Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime)
{
	SCompoundWidget::Tick(AllottedGeometry, InCurrentTime, InDeltaTime);
	const float ScreenWidth = static_cast<float>(AllottedGeometry.GetLocalSize().X);
	if (State.IsValid() && ScreenWidth > 1.0f)
	{
		State->SetPanelFraction(FMath::Clamp(RadiciEditorLook::PanelWidth / ScreenWidth, 0.0f, 0.6f));
	}
}

FReply SRadiciCharacterEditor::OnPreviewKeyDown(const FGeometry& MyGeometry, const FKeyEvent& InKeyEvent)
{
	if (!State.IsValid() || !State->IsLoaded() || !InKeyEvent.IsControlDown() || InKeyEvent.IsRepeat())
	{
		return SCompoundWidget::OnPreviewKeyDown(MyGeometry, InKeyEvent);
	}
	const FKey Pressed = InKeyEvent.GetKey();
	if (Pressed == EKeys::S)
	{
		FText Outcome;
		State->ToggleHiddenSliders(Outcome);
		StatusText = Outcome;
		return FReply::Handled();
	}
	if (Pressed == EKeys::D)
	{
		FText Outcome;
		State->TryIntimacyShortcut(Outcome);
		StatusText = Outcome;
		return FReply::Handled();
	}
	return SCompoundWidget::OnPreviewKeyDown(MyGeometry, InKeyEvent);
}

TSharedRef<SWidget> SRadiciCharacterEditor::MakeContentRow()
{
	return SNew(SVerticalBox)
		+ SVerticalBox::Slot()
		.AutoHeight()
		[
			SNew(STextBlock)
			.Text(FText::FromString(TEXT("Content")))
			.Font(RadiciEditorLook::Font(11.0f, true))
			.ColorAndOpacity(FSlateColor(RadiciEditorLook::AccentColor))
		]
		+ SVerticalBox::Slot()
		.AutoHeight()
		.Padding(FMargin(0.0f, 4.0f, 0.0f, 0.0f))
		[
			SNew(SCheckBox)
			.IsChecked_Lambda([this]()
			{
				return State.IsValid() && State->GetContentSettings().adult_confirmed ? ECheckBoxState::Checked : ECheckBoxState::Unchecked;
			})
			.OnCheckStateChanged_Lambda([this](ECheckBoxState NewState)
			{
				if (State.IsValid())
				{
					State->SetAdultConfirmed(NewState == ECheckBoxState::Checked);
				}
			})
			[
				SNew(STextBlock)
				.Text(FText::FromString(TEXT("I am 18 or older")))
				.Font(RadiciEditorLook::Font(10.0f))
				.ColorAndOpacity(FSlateColor(RadiciEditorLook::TextColor))
			]
		]
		+ SVerticalBox::Slot()
		.AutoHeight()
		.Padding(FMargin(0.0f, 6.0f, 0.0f, 0.0f))
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot()
			.AutoWidth()
			.VAlign(VAlign_Center)
			.Padding(FMargin(0.0f, 0.0f, 8.0f, 0.0f))
			[
				SNew(STextBlock)
				.Text(FText::FromString(TEXT("Intimate scenes")))
				.Font(RadiciEditorLook::Font(10.0f))
				.ColorAndOpacity(FSlateColor(RadiciEditorLook::DimColor))
			]
			+ SHorizontalBox::Slot()
			.FillWidth(1.0f)
			.Padding(FMargin(0.0f, 0.0f, 4.0f, 0.0f))
			[
				MakeLevelButton(TEXT("Off"), 0)
			]
			+ SHorizontalBox::Slot()
			.FillWidth(1.0f)
			.Padding(FMargin(0.0f, 0.0f, 4.0f, 0.0f))
			[
				MakeLevelButton(TEXT("Fade"), 1)
			]
			+ SHorizontalBox::Slot()
			.FillWidth(1.0f)
			[
				MakeLevelButton(TEXT("Explicit"), 2)
			]
		]
		+ SVerticalBox::Slot()
		.AutoHeight()
		.Padding(FMargin(0.0f, 4.0f, 0.0f, 0.0f))
		[
			SNew(STextBlock)
			.Text(FText::FromString(TEXT("Ctrl+S: intimate sliders. After Start story, Ctrl+D: intimate scene with Saelith (Explicit only).")))
			.AutoWrapText(true)
			.Font(RadiciEditorLook::Font(8.0f))
			.ColorAndOpacity(FSlateColor(RadiciEditorLook::DimColor))
		];
}

TSharedRef<SWidget> SRadiciCharacterEditor::MakeLevelButton(const TCHAR* Label, int32 Level)
{
	const radici::character::ContentLevel Target = static_cast<radici::character::ContentLevel>(Level);
	return SNew(SButton)
		.ButtonStyle(&FlatButtonStyle)
		.ButtonColorAndOpacity_Lambda([this, Target]()
		{
			const bool bSelected = State.IsValid() && State->GetContentLevel() == Target;
			return FSlateColor(bSelected ? RadiciEditorLook::SelectedColor : RadiciEditorLook::ButtonColor);
		})
		.IsEnabled_Lambda([this, Target]()
		{
			// Explicit waits for the 18+ confirmation.
			return State.IsValid() && (Target != radici::character::ContentLevel::Explicit || State->GetContentSettings().adult_confirmed);
		})
		.ContentPadding(FMargin(6.0f, 5.0f))
		.HAlign(HAlign_Center)
		.VAlign(VAlign_Center)
		.OnClicked_Lambda([this, Target]()
		{
			if (State.IsValid())
			{
				State->SetContentLevel(Target);
			}
			return FReply::Handled();
		})
		[
			SNew(STextBlock)
			.Text(FText::FromString(Label))
			.Font(RadiciEditorLook::Font(9.0f))
			.ColorAndOpacity(FSlateColor(RadiciEditorLook::TextColor))
		];
}

TSharedRef<SWidget> SRadiciCharacterEditor::MakeStoryCard()
{
	if (!State.IsValid())
	{
		return SNullWidget::NullWidget;
	}
	return SNew(SBox)
		.WidthOverride(440.0f)
		.Visibility_Lambda([this]()
		{
			return State.IsValid() && (State->IsStoryStarted() || State->HasSceneCard()) ? EVisibility::Visible : EVisibility::Collapsed;
		})
		[
			SNew(SBorder)
			.BorderImage(&PanelBrush)
			.Padding(FMargin(18.0f, 16.0f))
			[
				SNew(SVerticalBox)
				+ SVerticalBox::Slot()
				.AutoHeight()
				[
					SNew(STextBlock)
					.Text_Lambda([this]()
					{
						return State->HasSceneCard()
							? State->SceneText()
							: FText::FromString(TEXT("Both characters are saved. The story opens with the Immortal alone on the plain. Progress is kept: you can stop at any time and continue from here."));
					})
					.AutoWrapText(true)
					.Font(RadiciEditorLook::Font(11.0f))
					.ColorAndOpacity(FSlateColor(RadiciEditorLook::TextColor))
				]
				+ SVerticalBox::Slot()
				.AutoHeight()
				.HAlign(HAlign_Right)
				.Padding(FMargin(0.0f, 12.0f, 0.0f, 0.0f))
				[
					SNew(SHorizontalBox)
					+ SHorizontalBox::Slot()
					.AutoWidth()
					.Padding(FMargin(0.0f, 0.0f, 6.0f, 0.0f))
					[
						SNew(SBox)
						.Visibility_Lambda([this]() { return State->IsSceneOpen() ? EVisibility::Visible : EVisibility::Collapsed; })
						[
							MakeButton(FText::FromString(TEXT("Stop")), [this]() { State->StopScene(); })
						]
					]
					+ SHorizontalBox::Slot()
					.AutoWidth()
					.Padding(FMargin(0.0f, 0.0f, 6.0f, 0.0f))
					[
						SNew(SBox)
						.Visibility_Lambda([this]() { return State->IsSceneOpen() ? EVisibility::Visible : EVisibility::Collapsed; })
						[
							MakeButton(FText::FromString(TEXT("Skip")), [this]() { State->SkipScene(); })
						]
					]
					+ SHorizontalBox::Slot()
					.AutoWidth()
					.Padding(FMargin(0.0f, 0.0f, 6.0f, 0.0f))
					[
						SNew(SBox)
						.Visibility_Lambda([this]() { return State->HasSceneCard() && !State->IsSceneOpen() ? EVisibility::Visible : EVisibility::Collapsed; })
						[
							MakeButton(FText::FromString(TEXT("Close")), [this]() { State->CloseScene(); })
						]
					]
					+ SHorizontalBox::Slot()
					.AutoWidth()
					[
						SNew(SBox)
						.Visibility_Lambda([this]() { return State->IsStoryStarted() && !State->IsSceneOpen() ? EVisibility::Visible : EVisibility::Collapsed; })
						[
							MakeButton(FText::FromString(TEXT("Back to the editor")), [this]()
							{
								State->BackToEditor();
								StatusText = FText::GetEmpty();
							})
						]
					]
					+ SHorizontalBox::Slot()
					.AutoWidth()
					.Padding(FMargin(6.0f, 0.0f, 0.0f, 0.0f))
					[
						SNew(SBox)
						.Visibility_Lambda([this]() { return State->IsStoryStarted() && !State->HasSceneCard() ? EVisibility::Visible : EVisibility::Collapsed; })
						[
							MakeButton(FText::FromString(TEXT("Play")), [this]() { OnPlayStory.ExecuteIfBound(); })
						]
					]
				]
			]
		];
}

TSharedRef<SWidget> SRadiciCharacterEditor::MakeButton(const FText& Label, TFunction<void()> Action, bool bClickable)
{
	return SNew(SButton)
		.ButtonStyle(&FlatButtonStyle)
		.ButtonColorAndOpacity(FSlateColor(RadiciEditorLook::ButtonColor))
		.ContentPadding(FMargin(12.0f, 6.0f))
		.HAlign(HAlign_Center)
		.VAlign(VAlign_Center)
		.IsEnabled(bClickable)
		.OnClicked_Lambda([Action]()
		{
			if (Action)
			{
				Action();
			}
			return FReply::Handled();
		})
		[
			SNew(STextBlock)
			.Text(Label)
			.Font(RadiciEditorLook::Font(10.0f))
			.ColorAndOpacity(FSlateColor(RadiciEditorLook::TextColor))
		];
}

TSharedRef<SWidget> SRadiciCharacterEditor::MakeCharacterButton(int32 Which)
{
	const FText Label = Utf8ToText(State->Table().characters[static_cast<size_t>(Which)].label);
	return SNew(SButton)
		.ButtonStyle(&FlatButtonStyle)
		.ButtonColorAndOpacity_Lambda([this, Which]()
		{
			return FSlateColor(State->GetCharacterIndex() == Which ? RadiciEditorLook::SelectedColor : RadiciEditorLook::ButtonColor);
		})
		.ContentPadding(FMargin(8.0f, 8.0f))
		.HAlign(HAlign_Center)
		.VAlign(VAlign_Center)
		.OnClicked_Lambda([this, Which]()
		{
			SelectCharacter(Which);
			return FReply::Handled();
		})
		[
			SNew(STextBlock)
			.Text(Label)
			.Font(RadiciEditorLook::Font(10.0f, true))
			.ColorAndOpacity(FSlateColor(RadiciEditorLook::TextColor))
		];
}

TSharedRef<SWidget> SRadiciCharacterEditor::MakeSliderRow(int32 SliderIndex)
{
	const radici::character::SliderDef& Def = State->Table().sliders[static_cast<size_t>(SliderIndex)];
	const TSharedRef<SVerticalBox> Row = SNew(SVerticalBox)
		.Visibility_Lambda([this, SliderIndex]()
		{
			return State->IsSliderUsed(SliderIndex) ? EVisibility::Visible : EVisibility::Collapsed;
		})

		+ SVerticalBox::Slot()
		.AutoHeight()
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot()
			.FillWidth(1.0f)
			.VAlign(VAlign_Center)
			[
				SNew(STextBlock)
				.Text(Utf8ToText(Def.label))
				.Font(RadiciEditorLook::Font(10.0f))
				.ColorAndOpacity(FSlateColor(RadiciEditorLook::TextColor))
			]
			+ SHorizontalBox::Slot()
			.AutoWidth()
			.VAlign(VAlign_Center)
			[
				SNew(STextBlock)
				.Text_Lambda([this, SliderIndex]() { return State->FormatValue(SliderIndex); })
				.Font(RadiciEditorLook::Font(10.0f))
				.ColorAndOpacity(FSlateColor(RadiciEditorLook::DimColor))
			]
		]

		+ SVerticalBox::Slot()
		.AutoHeight()
		[
			SNew(SSlider)
			.Value_Lambda([this, SliderIndex]() { return State->GetNormalized(SliderIndex); })
			.OnValueChanged_Lambda([this, SliderIndex](float NewValue) { State->SetNormalized(SliderIndex, NewValue); })
			.SliderBarColor(FSlateColor(RadiciEditorLook::SliderBarColor))
			.SliderHandleColor(FSlateColor(RadiciEditorLook::SliderHandleColor))
		];

	if (!Def.low_label.empty() || !Def.high_label.empty())
	{
		Row->AddSlot()
		.AutoHeight()
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot()
			.FillWidth(1.0f)
			[
				SNew(STextBlock)
				.Text(Utf8ToText(Def.low_label))
				.Font(RadiciEditorLook::Font(8.0f))
				.ColorAndOpacity(FSlateColor(RadiciEditorLook::DimColor))
			]
			+ SHorizontalBox::Slot()
			.AutoWidth()
			[
				SNew(STextBlock)
				.Text(Utf8ToText(Def.high_label))
				.Font(RadiciEditorLook::Font(8.0f))
				.ColorAndOpacity(FSlateColor(RadiciEditorLook::DimColor))
			]
		];
	}
	return Row;
}

void SRadiciCharacterEditor::SelectCharacter(int32 Which)
{
	if (!State.IsValid())
	{
		return;
	}
	State->SetCharacterIndex(Which);
	RefreshName();
	StatusText = FText::GetEmpty();
}

void SRadiciCharacterEditor::RefreshName()
{
	if (NameBox.IsValid() && State.IsValid())
	{
		NameBox->SetText(FText::FromString(State->GetName()));
	}
}
