#pragma once

#include "CoreMinimal.h"

/** What the mission screen shows right now. The controller fills it every frame, the HUD only reads it. */
struct FRadiciMissionView
{
	struct FGoal
	{
		FText Text;
		FText Hint;  // progress, and which way to go
		bool bDone = false;
		bool bOptional = false;
	};

	// Playing
	bool bPlaying = false;
	FText Mission;
	FText Phase;
	TArray<FGoal> Goals;
	FText Line;             // spoken or thought
	FText Prompt;           // "Hold E: Drink", empty when there is nothing to do here
	float PromptProgress = 0.0f;
	bool bHidden = false;
	float Alert = 0.0f;     // how much of the player someone has noticed, 0..1
	float Warmth = -1.0f;   // below 0 when the mission has no cold
	TArray<FText> Choices;
	FText Notice;           // "Checkpoint", "Back to the last checkpoint"

	// Film
	bool bFilm = false;
	FText Caption;
	FText Sound;
	float Black = 0.0f;     // 0..1, the whole screen

	// Cards: the end of a mission, pause, errors
	FText CardTitle;
	FText CardText;
	FText CardKeys;
};
