#include "RadiciCharacterEditorController.h"

#include "Radici.h"
#include "RadiciCharacterEditorState.h"
#include "RadiciCharacterEditorTour.h"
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
	PrimaryActorTick.bCanEverTick = true;
}

void ARadiciCharacterEditorController::BeginPlay()
{
	Super::BeginPlay();
	if (!IsLocalController())
	{
		return;
	}

	Quality.Start();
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
	// Leaves change their green every 130 cm of the world: in the middle of such a square, all those she wears are alike.
	Stage = World->SpawnActor<ARadiciCharacterStage>(ARadiciCharacterStage::StaticClass(), FTransform(FVector(65.0, 65.0, 0.0)), SpawnParameters);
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

	if (Stage && EditorState->IsLoaded() && FRadiciCharacterEditorTour::IsWanted())
	{
		Tour = MakeShared<FRadiciCharacterEditorTour>(EditorState.ToSharedRef(), *Stage, NewEditor);
	}
}

void ARadiciCharacterEditorController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (Stage && !Stage->IsAtRest())
	{
		Quality.Excuse(0.5f);  // making a figure takes the whole processor: a coarser picture would not help
	}
	Quality.Tick(DeltaSeconds);
	if (Tour.IsValid())
	{
		Tour->Tick(DeltaSeconds);
	}
}

void ARadiciCharacterEditorController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Tour.Reset();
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
	Quality.Stop();
	Super::EndPlay(EndPlayReason);
}
