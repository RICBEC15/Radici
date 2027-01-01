#include "RadiciCharacterEditorGameMode.h"

#include "RadiciCharacterEditorController.h"

#include "GameFramework/Pawn.h"

ARadiciCharacterEditorGameMode::ARadiciCharacterEditorGameMode()
{
	PlayerControllerClass = ARadiciCharacterEditorController::StaticClass();
	// A plain pawn with nothing to move: the stage's camera does the viewing.
	DefaultPawnClass = APawn::StaticClass();
}
