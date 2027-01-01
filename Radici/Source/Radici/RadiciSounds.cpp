#include "RadiciSounds.h"

#include "RadiciArt.h"

#include "Components/AudioComponent.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/PackageName.h"
#include "Sound/SoundAttenuation.h"
#include "Sound/SoundBase.h"

namespace
{
	// Brings the whole mix up to the level of other games. The balance between sounds is set where they are played.
	constexpr float Loud = 1.8f;
}

USoundBase* URadiciSounds::Pick(const FString& Name)
{
	int32* Count = Choices.Find(Name);
	if (!Count)
	{
		int32 Found = 0;
		while (FPackageName::DoesPackageExist(FString::Printf(TEXT("/Game/Era1/Sounds/%s_%d"), *Name, Found + 1)))
		{
			++Found;
		}
		Count = &Choices.Add(Name, Found);
	}
	FString Full = Name;
	if (*Count > 0)
	{
		// Never the same one twice in a row.
		int32& Last = LastChoice.FindOrAdd(Name, INDEX_NONE);
		int32 Choice = FMath::RandHelper(*Count);
		Choice = Choice == Last ? (Choice + 1) % *Count : Choice;
		Last = Choice;
		Full = FString::Printf(TEXT("%s_%d"), *Name, Choice + 1);
	}
	if (const TObjectPtr<USoundBase>* Known = Loaded.Find(Full))
	{
		return *Known;
	}
	return Loaded.Add(Full, RadiciArt::Sound(Full));
}

USoundAttenuation* URadiciSounds::Fading(float Reach)
{
	TObjectPtr<USoundAttenuation>& Made = Fadings.FindOrAdd(FMath::RoundToInt32(Reach));
	if (!Made)
	{
		Made = NewObject<USoundAttenuation>(this);
		FSoundAttenuationSettings& Settings = Made->Attenuation;
		Settings.DistanceAlgorithm = EAttenuationDistanceModel::NaturalSound;
		Settings.dBAttenuationAtMax = -42.0f;
		Settings.AttenuationShapeExtents = FVector(Reach * 0.07);
		Settings.FalloffDistance = Reach * 0.93f;
		Settings.bAttenuateWithLPF = true;  // far sounds lose their edge
		Settings.LPFRadiusMin = Reach * 0.15f;
		Settings.LPFRadiusMax = Reach;
		Settings.LPFFrequencyAtMax = 2600.0f;
	}
	return Made;
}

void URadiciSounds::Turn(const FString& Key, UAudioComponent* Player, float Volume, float Seconds)
{
	float& Now = Volumes.FindOrAdd(Key, 0.0f);
	if (!Player || FMath::Abs(Now - Volume) < 0.015f)
	{
		return;
	}
	if (Volume <= 0.0f)
	{
		Player->FadeOut(Seconds, 0.0f);
	}
	else if (Now <= 0.0f || !Player->IsPlaying())
	{
		Player->FadeIn(Seconds, Volume);
	}
	else
	{
		Player->AdjustVolume(Seconds, Volume);
	}
	Now = Volume;
}

void URadiciSounds::Bed(const FString& Name, float Volume, float Seconds)
{
	TObjectPtr<UAudioComponent>* Player = Players.Find(Name);
	if (!Player)
	{
		if (Volume <= 0.0f)
		{
			return;
		}
		Player = &Players.Add(Name, UGameplayStatics::CreateSound2D(this, Pick(Name), Loud, 1.0f, 0.0f, nullptr, true, false));
	}
	Turn(Name, *Player, Volume, Seconds);
}

void URadiciSounds::Source(const FString& Key, const FString& Name, const FVector& Place, float Volume, float Reach, float Seconds)
{
	TObjectPtr<UAudioComponent>* Player = Players.Find(Key);
	if (!Player)
	{
		USoundBase* Sound = Volume > 0.0f ? Pick(Name) : nullptr;
		if (!Sound || !GetOwner() || !GetWorld() || !GetWorld()->GetAudioDeviceRaw())
		{
			return;
		}
		UAudioComponent* Made = NewObject<UAudioComponent>(GetOwner());
		Made->bAutoActivate = false;
		Made->bAutoDestroy = false;
		Made->SetSound(Sound);
		Made->VolumeMultiplier = Loud;
		Made->AttenuationSettings = Fading(Reach);
		Made->SetWorldLocation(Place);
		Made->RegisterComponent();
		Player = &Players.Add(Key, Made);
	}
	if (*Player)
	{
		(*Player)->SetWorldLocation(Place);
	}
	Turn(Key, *Player, Volume, Seconds);
}

void URadiciSounds::Play(const FString& Name, float Volume)
{
	if (USoundBase* Sound = Pick(Name))
	{
		UGameplayStatics::PlaySound2D(this, Sound, Volume * Loud);
	}
}

void URadiciSounds::PlayAt(const FString& Name, const FVector& Place, float Volume, float Reach, float Pitch)
{
	if (USoundBase* Sound = Pick(Name))
	{
		UGameplayStatics::PlaySoundAtLocation(this, Sound, Place, FRotator::ZeroRotator, Volume * Loud, Pitch, 0.0f, Fading(Reach));
	}
}

void URadiciSounds::Hush(float Seconds)
{
	for (const TPair<FString, TObjectPtr<UAudioComponent>>& Each : Players)
	{
		Turn(Each.Key, Each.Value, 0.0f, Seconds);
	}
}

void URadiciSounds::Pause(bool bPause)
{
	if (bPaused == bPause)
	{
		return;
	}
	bPaused = bPause;
	for (const TPair<FString, TObjectPtr<UAudioComponent>>& Each : Players)
	{
		if (Each.Value)
		{
			Each.Value->SetPaused(bPause);
		}
	}
}
