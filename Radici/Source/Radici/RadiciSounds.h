#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"

#include "RadiciSounds.generated.h"

class UAudioComponent;
class USoundAttenuation;
class USoundBase;

/** Plays the sounds of Content/Era1/Sounds: beds that stay on and fade, and single sounds, here or in a place. */
UCLASS()
class URadiciSounds : public UActorComponent
{
	GENERATED_BODY()

public:
	/** A sound all around that stays on. It goes softly to its new volume, and off at 0. */
	void Bed(const FString& Name, float Volume, float Seconds = 2.0f);
	/** The same from a place in the world. Key tells apart two places with the same sound. Reach in cm. */
	void Source(const FString& Key, const FString& Name, const FVector& Place, float Volume, float Reach, float Seconds = 1.0f);
	/** Once. Picks one of Name_1, Name_2... when there are several. */
	void Play(const FString& Name, float Volume = 1.0f);
	void PlayAt(const FString& Name, const FVector& Place, float Volume, float Reach, float Pitch = 1.0f);
	/** Every bed and source off. */
	void Hush(float Seconds = 1.5f);
	void Pause(bool bPause);

private:
	USoundBase* Pick(const FString& Name);
	USoundAttenuation* Fading(float Reach);
	void Turn(const FString& Key, UAudioComponent* Player, float Volume, float Seconds);

	UPROPERTY()
	TMap<FString, TObjectPtr<UAudioComponent>> Players;
	UPROPERTY()
	TMap<int32, TObjectPtr<USoundAttenuation>> Fadings;
	UPROPERTY()
	TMap<FString, TObjectPtr<USoundBase>> Loaded;
	TMap<FString, float> Volumes;
	TMap<FString, int32> Choices;    // how many variants each name has
	TMap<FString, int32> LastChoice;
	bool bPaused = false;
};
