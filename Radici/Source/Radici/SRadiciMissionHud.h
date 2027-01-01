#pragma once

#include "CoreMinimal.h"
#include "RadiciMissionView.h"
#include "Styling/SlateBrush.h"
#include "Brushes/SlateColorBrush.h"
#include "Widgets/SCompoundWidget.h"

/** Goals, subtitles, prompts, choices, film bars and cards. Everything is played with keys or a gamepad. */
class SRadiciMissionHud : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SRadiciMissionHud) {}
		SLATE_ARGUMENT(TSharedPtr<FRadiciMissionView>, View)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

private:
	static constexpr int32 MaxGoals = 4;
	static constexpr int32 MaxChoices = 4;

	TSharedRef<SWidget> MakeGoals();
	TSharedRef<SWidget> MakeLowerThird();
	TSharedRef<SWidget> MakeBody();
	TSharedRef<SWidget> MakeCard();
	TSharedRef<SWidget> MakeFilm();

	TSharedPtr<FRadiciMissionView> View;
	FSlateColorBrush PanelBrush = FSlateColorBrush(FLinearColor(0.012f, 0.013f, 0.016f, 0.72f));
	FSlateColorBrush BlackBrush = FSlateColorBrush(FLinearColor::Black);
};
