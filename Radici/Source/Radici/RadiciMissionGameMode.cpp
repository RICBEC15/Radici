#include "RadiciMissionGameMode.h"

#include "RadiciMissionController.h"

#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"

ARadiciMissionGameMode::ARadiciMissionGameMode()
{
	PlayerControllerClass = ARadiciMissionController::StaticClass();
	// The stage draws the Immortal and holds the camera.
	DefaultPawnClass = APawn::StaticClass();
}

void ARadiciMissionGameMode::Open(const UObject* WorldContext)
{
	UGameplayStatics::OpenLevel(WorldContext, FName(TEXT("/Engine/Maps/Entry")), true, TEXT("game=/Script/Radici.RadiciMissionGameMode"));
}
