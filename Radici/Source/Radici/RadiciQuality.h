#pragma once

#include "CoreMinimal.h"

/**
 * The best picture this computer can draw at a good pace, for the missions and for the character editor.
 * It starts from the project's settings, or two steps down on a graphics chip inside the processor, and goes down a step
 * when a few seconds in a row are too slow. It never goes back up, so nothing flickers between two looks.
 * -RadiciQuality=<0 to 4> keeps one step (0 is the best); without it the game finds its own.
 */
class FRadiciQuality
{
public:
	/** Reads the command line. */
	void Start();
	void Tick(float DeltaSeconds);
	/** Something else keeps the computer busy: for so many seconds from now, how slow it is says nothing about the picture. */
	void Excuse(float Longer);
	/** Puts back the settings it found: inside the Unreal editor they would outlive the game. */
	void Stop();

private:
	void Set(const TCHAR* Name, float Value);

	int32 Fixed = -1, Down = 0, Frames = 0;
	float Wait = 4.0f, Seconds = 0.0f, Percent = 0.0f, Stretch = 0.0f;
	TMap<FString, float> Before;  // the settings it found
};
