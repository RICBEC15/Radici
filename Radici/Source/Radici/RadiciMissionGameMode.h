#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "RadiciMissionGameMode.generated.h"

/** The story: plays the missions of data/missions/era1 in order. */
UCLASS()
class RADICI_API ARadiciMissionGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ARadiciMissionGameMode();

	/** Leaves the current screen for the story, in the engine's empty map. */
	static void Open(const UObject* WorldContext);
};
