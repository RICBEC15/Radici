#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "RadiciCharacterEditorGameMode.generated.h"

/** Starts the game in the character editor, for now the only screen. */
UCLASS()
class RADICI_API ARadiciCharacterEditorGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ARadiciCharacterEditorGameMode();
};
