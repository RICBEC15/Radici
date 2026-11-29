#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "RadiciCharacterEditorController.generated.h"

class ARadiciCharacterStage;
class FRadiciCharacterEditorState;
class SWidget;

/** Opens the character editor: builds the stage, shows the editor panel and gives the mouse to the UI. */
UCLASS()
class RADICI_API ARadiciCharacterEditorController : public APlayerController
{
	GENERATED_BODY()

public:
	ARadiciCharacterEditorController();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	UPROPERTY()
	TObjectPtr<ARadiciCharacterStage> Stage;

	TSharedPtr<FRadiciCharacterEditorState> EditorState;
	TSharedPtr<SWidget> EditorWidget;
};
