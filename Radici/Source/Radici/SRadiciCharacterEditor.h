#pragma once

#include "CoreMinimal.h"
#include "Brushes/SlateColorBrush.h"
#include "Styling/SlateTypes.h"
#include "Widgets/DeclarativeSyntaxSupport.h"
#include "Widgets/SCompoundWidget.h"

class FRadiciCharacterEditorState;
class SEditableTextBox;

/**
 * The character editor screen. On the left, a panel with the character switch (the Immortal or
 * Saelith), the name, every slider by group, and Randomize, Reset, Save and Load. The rest of the
 * screen shows the stage: dragging turns the body and tilts the view, the wheel zooms to the face.
 */
class SRadiciCharacterEditor : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SRadiciCharacterEditor) {}
		SLATE_ARGUMENT(TSharedPtr<FRadiciCharacterEditorState>, State)
		// Shown under the buttons at start, e.g. why the slider table could not be read.
		SLATE_ARGUMENT(FText, Message)
		SLATE_EVENT(FSimpleDelegate, OnQuit)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

	virtual void Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime) override;

private:
	TSharedRef<SWidget> MakeButton(const FText& Label, TFunction<void()> Action, bool bClickable = true);
	TSharedRef<SWidget> MakeCharacterButton(int32 Which);
	TSharedRef<SWidget> MakeSliderRow(int32 SliderIndex);
	void SelectCharacter(int32 Which);
	void RefreshName();

	TSharedPtr<FRadiciCharacterEditorState> State;
	TSharedPtr<SEditableTextBox> NameBox;
	FSimpleDelegate OnQuit;
	FText StatusText;

	FSlateColorBrush PanelBrush = FSlateColorBrush(FLinearColor(0.012f, 0.013f, 0.016f, 0.86f));
	FButtonStyle FlatButtonStyle;
};
