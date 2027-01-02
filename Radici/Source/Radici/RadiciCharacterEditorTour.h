#pragma once

#include "CoreMinimal.h"

class ARadiciCharacterStage;
class FRadiciCharacterEditorState;
class SWidget;

/**
 * An unattended check of the character editor: -RadiciTour[=<parts>] [-RadiciShots=<folder>]. It uses the screen the
 * way a player does, mouse and keys on the real buttons and sliders, and the log says what worked. The parts, with
 * commas in between: "immortal" and "elf" take pictures of one character with all the sliders where they start, while
 * one moves, and with all at their lowest and at their highest; "buttons" tries every button; "speed" counts the
 * frames while nobody touches anything; "each-immortal" and "each-elf", only if asked for by name, move one slider at
 * a time. It quits at the end; with -RadiciAutoplay it presses Play instead, and the missions go on by themselves.
 */
class FRadiciCharacterEditorTour
{
public:
	FRadiciCharacterEditorTour(TSharedRef<FRadiciCharacterEditorState> InState, ARadiciCharacterStage& InStage, TSharedRef<SWidget> InScreen);
	~FRadiciCharacterEditorTour();

	static bool IsWanted();
	void Tick(float DeltaSeconds);

private:
	// The script: each of these adds steps, done one a frame.
	void Press(const FString& Label);
	void Type(const FString& Label, const FString& Text);
	/** With a picture it is taken on the way, of whatever is on the stage then; without, the log says how fast it went. */
	void Drag(const FString& Slider, double From, double To, double Seconds, const FString& Picture = FString());
	void Watch(const FString& What, double Seconds);
	void TurnTo(float Yaw);
	void AllSliders(float Where);
	void OneSlider(const FString& Id, float Where);
	void Rest();
	void Shot(const FString& Name);
	void Expect(const FString& What, TFunction<bool()> Check);
	void Do(TFunction<void()> Action);

	void Portraits(const FString& Name);
	void Moving(const FString& Name);
	void Buttons();
	void EachSlider(const FString& Who);
	void Finish();

	void Note(bool bGood, const FString& What);
	void TakePicture(const FString& Name);
	void Mouse(const FVector2D& Place, bool bDown);
	TSharedPtr<SWidget> Find(const FName& Kind, const FString& Label) const;
	/** Whether what is written on each button can be read to the end. */
	bool LabelsFit() const;

	TSharedRef<FRadiciCharacterEditorState> State;
	TWeakObjectPtr<ARadiciCharacterStage> Stage;
	TSharedRef<SWidget> Screen;

	TArray<TFunction<bool()>> Steps;  // true = over
	int32 Done = 0;
	double Waited = 0.0;              // seconds in the step being done
	int32 Frames = 0;                 // and frames
	double Frame = 0.0;
	FVector2D Cursor = FVector2D::ZeroVector;
	bool bHeld = false;

	FString ShotFolder;
	int32 Shots = 0;
	int32 Checks = 0, Failures = 0;
};
