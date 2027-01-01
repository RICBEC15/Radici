#include "RadiciCharacterEditorController.h"

#include "Radici.h"
#include "RadiciCharacterEditorState.h"
#include "RadiciCharacterStage.h"
#include "RadiciMissionGameMode.h"
#include "SRadiciCharacterEditor.h"

#include "Engine/GameViewportClient.h"
#include "Engine/World.h"

ARadiciCharacterEditorController::ARadiciCharacterEditorController()
{
	bShowMouseCursor = true;
	// The stage camera is the view; possessing the pawn must not take it over.
	bAutoManageActiveCameraTarget = false;
}

void ARadiciCharacterEditorController::BeginPlay()
{
	Super::BeginPlay();
	if (!IsLocalController())
	{
		return;
	}

	EditorState = MakeShared<FRadiciCharacterEditorState>();
	FString LoadError;
	if (!EditorState->Load(LoadError))
	{
		UE_LOG(LogRadici, Error, TEXT("Character editor: %s"), *LoadError);
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	FActorSpawnParameters SpawnParameters;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	Stage = World->SpawnActor<ARadiciCharacterStage>(ARadiciCharacterStage::StaticClass(), FTransform::Identity, SpawnParameters);
	if (Stage)
	{
		Stage->SetEditorState(EditorState);
		SetViewTarget(Stage.Get());
	}

	UGameViewportClient* ViewportClient = World->GetGameViewport();
	if (!ViewportClient)
	{
		return;
	}
	TWeakObjectPtr<ARadiciCharacterEditorController> WeakController(this);
	const TSharedRef<SRadiciCharacterEditor> NewEditor = SNew(SRadiciCharacterEditor)
		.State(EditorState)
		.Message(FText::FromString(LoadError))
		.OnQuit_Lambda([WeakController]()
		{
			if (WeakController.IsValid())
			{
				WeakController->ConsoleCommand(TEXT("quit"));
			}
		})
		.OnPlayStory_Lambda([WeakController]()
		{
			if (WeakController.IsValid())
			{
				ARadiciMissionGameMode::Open(WeakController.Get());
			}
		});
	EditorWidget = NewEditor;
	ViewportClient->AddViewportWidgetContent(NewEditor, 10);

	FInputModeUIOnly InputMode;
	InputMode.SetWidgetToFocus(NewEditor);
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	SetInputMode(InputMode);
}

void ARadiciCharacterEditorController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (EditorWidget.IsValid())
	{
		if (UWorld* World = GetWorld())
		{
			if (UGameViewportClient* ViewportClient = World->GetGameViewport())
			{
				ViewportClient->RemoveViewportWidgetContent(EditorWidget.ToSharedRef());
			}
		}
		EditorWidget.Reset();
	}
	Super::EndPlay(EndPlayReason);
}
