#include "SRadiciMissionHud.h"

#include "Styling/CoreStyle.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Notifications/SProgressBar.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Text/STextBlock.h"

namespace RadiciMissionLook
{
	const FLinearColor TextColor(0.93f, 0.92f, 0.89f);
	const FLinearColor DimColor(0.62f, 0.63f, 0.65f);
	const FLinearColor AccentColor(0.91f, 0.67f, 0.36f);
	const FLinearColor AlertColor(1.0f, 0.42f, 0.28f);
	const FLinearColor ColdColor(0.45f, 0.72f, 1.0f);

	inline FSlateFontInfo Font(float Size, const TCHAR* Face = TEXT("Regular"))
	{
		return FCoreStyle::GetDefaultFontStyle(Face, Size);
	}

	inline EVisibility Show(bool bVisible)
	{
		return bVisible ? EVisibility::HitTestInvisible : EVisibility::Collapsed;
	}
}

void SRadiciMissionHud::Construct(const FArguments& InArgs)
{
	View = InArgs._View;
	SetVisibility(EVisibility::HitTestInvisible);
	ChildSlot
	[
		SNew(SOverlay)
		+ SOverlay::Slot() [ MakeFilm() ]
		+ SOverlay::Slot().HAlign(HAlign_Left).VAlign(VAlign_Top).Padding(FMargin(28.0f, 24.0f)) [ MakeGoals() ]
		+ SOverlay::Slot().HAlign(HAlign_Right).VAlign(VAlign_Top).Padding(FMargin(28.0f, 24.0f)) [ MakeBody() ]
		+ SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Bottom).Padding(FMargin(28.0f, 0.0f, 28.0f, 54.0f)) [ MakeLowerThird() ]
		+ SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Center) [ MakeCard() ]
	];
}

TSharedRef<SWidget> SRadiciMissionHud::MakeGoals()
{
	using namespace RadiciMissionLook;
	TSharedRef<SVerticalBox> List = SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight()
		[
			SNew(STextBlock).Font(Font(10.0f)).ColorAndOpacity(AccentColor)
			.Text_Lambda([this]() { return View->Mission; })
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 2.0f, 0.0f, 6.0f))
		[
			SNew(STextBlock).Font(Font(16.0f, TEXT("Bold"))).ColorAndOpacity(TextColor)
			.Text_Lambda([this]() { return View->Phase; })
		];
	for (int32 Index = 0; Index < MaxGoals; ++Index)
	{
		List->AddSlot().AutoHeight().Padding(FMargin(0.0f, 3.0f))
		[
			SNew(SHorizontalBox)
			.Visibility_Lambda([this, Index]() { return Show(View->Goals.IsValidIndex(Index)); })
			+ SHorizontalBox::Slot().FillWidth(1.0f)
			[
				SNew(STextBlock).Font(Font(11.5f)).AutoWrapText(true)
				.Text_Lambda([this, Index]()
				{
					if (!View->Goals.IsValidIndex(Index))
					{
						return FText::GetEmpty();
					}
					const FRadiciMissionView::FGoal& Goal = View->Goals[Index];
					return Goal.bOptional ? FText::Format(FText::FromString(TEXT("{0} (if you like)")), Goal.Text) : Goal.Text;
				})
				.ColorAndOpacity_Lambda([this, Index]()
				{
					const bool bDim = View->Goals.IsValidIndex(Index) && (View->Goals[Index].bDone || View->Goals[Index].bOptional);
					return FSlateColor(bDim ? DimColor : TextColor);
				})
			]
			+ SHorizontalBox::Slot().AutoWidth().Padding(FMargin(14.0f, 0.0f, 0.0f, 0.0f))
			[
				SNew(STextBlock).Font(Font(11.5f, TEXT("Bold"))).ColorAndOpacity(AccentColor)
				.Text_Lambda([this, Index]() { return View->Goals.IsValidIndex(Index) ? View->Goals[Index].Hint : FText::GetEmpty(); })
			]
		];
	}
	return SNew(SBox).WidthOverride(360.0f)
		.Visibility_Lambda([this]() { return Show(View->bPlaying); })
		[
			SNew(SBorder).BorderImage(&PanelBrush).Padding(FMargin(16.0f, 12.0f)) [ List ]
		];
}

TSharedRef<SWidget> SRadiciMissionHud::MakeBody()
{
	using namespace RadiciMissionLook;
	return SNew(SBox).WidthOverride(220.0f)
		.Visibility_Lambda([this]() { return Show(View->bPlaying); })
		[
			SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Right)
			[
				SNew(STextBlock).Font(Font(12.0f, TEXT("Bold"))).ShadowOffset(FVector2D(1.0, 1.0))
				.Text_Lambda([this]()
				{
					return FText::FromString(View->Alert > 0.0f ? TEXT("Something is looking at you") : View->bHidden ? TEXT("Hidden") : TEXT(""));
				})
				.ColorAndOpacity_Lambda([this]() { return FSlateColor(View->Alert > 0.0f ? AlertColor : AccentColor); })
			]
			+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 6.0f))
			[
				SNew(SVerticalBox)
				.Visibility_Lambda([this]() { return Show(View->Warmth >= 0.0f); })
				+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Right)
				[
					SNew(STextBlock).Font(Font(10.0f)).ColorAndOpacity(TextColor).ShadowOffset(FVector2D(1.0, 1.0))
					.Text(FText::FromString(TEXT("Warmth")))
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 3.0f))
				[
					SNew(SBox).HeightOverride(8.0f)
					[
						SNew(SProgressBar)
						.Percent_Lambda([this]() { return TOptional<float>(FMath::Max(View->Warmth, 0.0f)); })
						.FillColorAndOpacity_Lambda([this]() { return FSlateColor(View->Warmth < 0.3f ? ColdColor : AccentColor); })
					]
				]
			]
			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Right).Padding(FMargin(0.0f, 4.0f))
			[
				SNew(STextBlock).Font(Font(10.0f)).ColorAndOpacity(TextColor).ShadowOffset(FVector2D(1.0, 1.0))
				.Text_Lambda([this]() { return View->Notice; })
			]
		];
}

TSharedRef<SWidget> SRadiciMissionHud::MakeLowerThird()
{
	using namespace RadiciMissionLook;
	TSharedRef<SVerticalBox> Choices = SNew(SVerticalBox)
		.Visibility_Lambda([this]() { return Show(View->Choices.Num() > 0); });
	for (int32 Index = 0; Index < MaxChoices; ++Index)
	{
		Choices->AddSlot().AutoHeight().Padding(FMargin(0.0f, 3.0f)).HAlign(HAlign_Center)
		[
			SNew(SBorder).BorderImage(&PanelBrush).Padding(FMargin(14.0f, 7.0f))
			.Visibility_Lambda([this, Index]() { return Show(View->Choices.IsValidIndex(Index)); })
			[
				SNew(STextBlock).Font(Font(13.0f)).ColorAndOpacity(TextColor)
				.Text_Lambda([this, Index]() { return View->Choices.IsValidIndex(Index) ? View->Choices[Index] : FText::GetEmpty(); })
			]
		];
	}
	return SNew(SBox).MaxDesiredWidth(820.0f)
		.Visibility_Lambda([this]() { return Show(View->bPlaying); })
		[
			SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center) [ Choices ]
			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(FMargin(0.0f, 8.0f))
			[
				SNew(SBorder).BorderImage(&PanelBrush).Padding(FMargin(14.0f, 8.0f))
				.Visibility_Lambda([this]() { return Show(!View->Prompt.IsEmpty()); })
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)
					[
						SNew(STextBlock).Font(Font(13.0f, TEXT("Bold"))).ColorAndOpacity(AccentColor)
						.Text_Lambda([this]() { return View->Prompt; })
					]
					+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 5.0f, 0.0f, 0.0f))
					[
						SNew(SBox).HeightOverride(5.0f).MinDesiredWidth(180.0f)
						[
							SNew(SProgressBar).FillColorAndOpacity(FSlateColor(AccentColor))
							.Percent_Lambda([this]() { return TOptional<float>(View->PromptProgress); })
						]
					]
				]
			]
			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)
			[
				SNew(SBorder).BorderImage(&PanelBrush).Padding(FMargin(18.0f, 10.0f))
				.Visibility_Lambda([this]() { return Show(!View->Line.IsEmpty()); })
				[
					SNew(STextBlock).Font(Font(15.0f)).ColorAndOpacity(TextColor).WrapTextAt(760.0f).Justification(ETextJustify::Center)
					.Text_Lambda([this]() { return View->Line; })
				]
			]
		];
}

TSharedRef<SWidget> SRadiciMissionHud::MakeFilm()
{
	using namespace RadiciMissionLook;
	auto Bar = [this]()
	{
		return SNew(SBox).HeightOverride(84.0f).Visibility_Lambda([this]() { return Show(View->bFilm); })
			[ SNew(SBorder).BorderImage(&BlackBrush) ];
	};
	return SNew(SOverlay)
		+ SOverlay::Slot()
		[
			SNew(SBorder).BorderImage(&BlackBrush)
			.BorderBackgroundColor_Lambda([this]() { return FSlateColor(FLinearColor(1.0f, 1.0f, 1.0f, FMath::Min(View->Black, 1.0f))); })
			.Visibility_Lambda([this]() { return Show(View->Black > 0.0f); })
		]
		+ SOverlay::Slot().VAlign(VAlign_Top) [ Bar() ]
		+ SOverlay::Slot().VAlign(VAlign_Bottom) [ Bar() ]
		+ SOverlay::Slot().HAlign(HAlign_Center).VAlign(VAlign_Bottom).Padding(FMargin(28.0f, 0.0f, 28.0f, 100.0f))
		[
			SNew(SVerticalBox)
			.Visibility_Lambda([this]() { return Show(View->bFilm); })
			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)
			[
				SNew(STextBlock).Font(Font(20.0f)).ColorAndOpacity(TextColor).ShadowOffset(FVector2D(1.0, 1.0))
				.Text_Lambda([this]() { return View->Caption; })
			]
			+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center).Padding(FMargin(0.0f, 8.0f, 0.0f, 0.0f))
			[
				SNew(STextBlock).Font(Font(12.0f, TEXT("Italic"))).ColorAndOpacity(DimColor).ShadowOffset(FVector2D(1.0, 1.0))
				.Text_Lambda([this]() { return View->Sound; })
			]
		]
		+ SOverlay::Slot().HAlign(HAlign_Right).VAlign(VAlign_Bottom).Padding(FMargin(28.0f, 30.0f))
		[
			SNew(STextBlock).Font(Font(10.0f)).ColorAndOpacity(DimColor)
			.Visibility_Lambda([this]() { return Show(View->bFilm); })
			.Text(FText::FromString(TEXT("Enter: skip    P: pause")))
		];
}

TSharedRef<SWidget> SRadiciMissionHud::MakeCard()
{
	using namespace RadiciMissionLook;
	return SNew(SBox).WidthOverride(620.0f)
		.Visibility_Lambda([this]() { return Show(!View->CardTitle.IsEmpty()); })
		[
			SNew(SBorder).BorderImage(&PanelBrush).Padding(FMargin(30.0f, 26.0f))
			[
				SNew(SVerticalBox)
				+ SVerticalBox::Slot().AutoHeight()
				[
					SNew(STextBlock).Font(Font(22.0f, TEXT("Bold"))).ColorAndOpacity(AccentColor)
					.Text_Lambda([this]() { return View->CardTitle; })
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 14.0f))
				[
					SNew(STextBlock).Font(Font(13.5f)).ColorAndOpacity(TextColor).WrapTextAt(560.0f)
					.Text_Lambda([this]() { return View->CardText; })
				]
				+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Right)
				[
					SNew(STextBlock).Font(Font(11.0f)).ColorAndOpacity(DimColor)
					.Text_Lambda([this]() { return View->CardKeys; })
				]
			]
		];
}
