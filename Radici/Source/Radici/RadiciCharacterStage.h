#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Tasks/Task.h"
#include "RadiciCharacterStage.generated.h"

class FRadiciCharacterEditorState;
class UCameraComponent;
class UDirectionalLightComponent;
class UProceduralMeshComponent;
class USkyLightComponent;
struct FRadiciMaking;

/**
 * The character editor's photo studio: bare earth and a dark wall, the light of a clear day, the camera, and the
 * character on a turntable, dressed and breathing as in the missions. When the editor state changes it makes the
 * character again on other threads, so the screen never waits: a quick coarse one while a slider moves, and the
 * fine one once it rests.
 */
UCLASS()
class RADICI_API ARadiciCharacterStage : public AActor
{
	GENERATED_BODY()

public:
	ARadiciCharacterStage();

	void SetEditorState(TSharedPtr<FRadiciCharacterEditorState> InState);

	/** For the unattended tour: how many figures were shown so far, and whether the last one is the finished one. */
	int32 GetBuilds() const { return Builds; }
	bool IsAtRest() const;

	virtual void Tick(float DeltaSeconds) override;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type Reason) override;

private:
	UDirectionalLightComponent* MakeLight(FName ComponentName, const FRotator& Direction, float Lux, const FLinearColor& LightColor, bool bShadows);
	void BuildBackdrop();
	/** Starts making what the sliders ask for, and shows what is ready. */
	void KeepUp();
	void Present(const TSharedRef<FRadiciMaking>& Made);
	void UpdateCamera(float DeltaSeconds);

	UPROPERTY()
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY()
	TObjectPtr<UProceduralMeshComponent> Ground;

	UPROPERTY()
	TObjectPtr<UProceduralMeshComponent> Backdrop;

	UPROPERTY()
	TObjectPtr<USceneComponent> Turntable;

	UPROPERTY()
	TObjectPtr<UProceduralMeshComponent> BodyMesh;

	UPROPERTY()
	TObjectPtr<UProceduralMeshComponent> HeadMesh;

	UPROPERTY()
	TObjectPtr<UCameraComponent> Camera;

	UPROPERTY()
	TObjectPtr<UDirectionalLightComponent> KeyLight;

	UPROPERTY()
	TObjectPtr<UDirectionalLightComponent> FillLight;

	UPROPERTY()
	TObjectPtr<UDirectionalLightComponent> RimLight;

	UPROPERTY()
	TObjectPtr<USkyLightComponent> SkyLight;

	TSharedPtr<FRadiciCharacterEditorState> EditorState;
	TSharedPtr<FRadiciMaking> Making;  // on its way, in MakingTask
	TSharedPtr<FRadiciMaking> Shown;
	UE::Tasks::FTask MakingTask;
	int32 Builds = 0;
	float SmoothedZoom = 0.0f;

	// From the character on the turntable, for framing.
	FVector HeadCenter = FVector(0.0, 0.0, 166.0);
	FVector HeadMoved = FVector::ZeroVector;  // by the way it stands
	float FigureHeight = 180.0f;
	float HeadHeight = 23.0f;
};
