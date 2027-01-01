#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RadiciCharacterStage.generated.h"

class FRadiciCharacterEditorState;
class UCameraComponent;
class UDirectionalLightComponent;
class UMaterialInstanceDynamic;
class UMaterialInterface;
class UProceduralMeshComponent;

/**
 * The character editor's photo studio: a floor and a dome, four lights, the camera, and the body on a
 * turntable. It rebuilds the body when the editor state changes, with a quick draft while a slider
 * moves and the fine mesh once it rests.
 */
UCLASS()
class RADICI_API ARadiciCharacterStage : public AActor
{
	GENERATED_BODY()

public:
	ARadiciCharacterStage();

	void SetEditorState(TSharedPtr<FRadiciCharacterEditorState> InState);

	virtual void Tick(float DeltaSeconds) override;

protected:
	virtual void BeginPlay() override;

private:
	UDirectionalLightComponent* MakeLight(FName ComponentName, const FRotator& Direction, float Lux, const FLinearColor& LightColor, bool bShadows);
	void BuildBackdrop();
	void BuildBody(float CellSize);
	void UpdateCamera(float DeltaSeconds);
	UMaterialInstanceDynamic* GetSectionMaterial(TArray<TObjectPtr<UMaterialInstanceDynamic>>& Pool, int32 Slot, const FLinearColor& BaseColor);

	UPROPERTY()
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY()
	TObjectPtr<UProceduralMeshComponent> Backdrop;

	UPROPERTY()
	TObjectPtr<USceneComponent> Turntable;

	UPROPERTY()
	TObjectPtr<UProceduralMeshComponent> BodyMesh;

	UPROPERTY()
	TObjectPtr<UCameraComponent> Camera;

	UPROPERTY()
	TObjectPtr<UDirectionalLightComponent> KeyLight;

	UPROPERTY()
	TObjectPtr<UDirectionalLightComponent> FillLight;

	UPROPERTY()
	TObjectPtr<UDirectionalLightComponent> RimLight;

	UPROPERTY()
	TObjectPtr<UDirectionalLightComponent> BounceLight;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> BaseMaterial;

	UPROPERTY()
	TArray<TObjectPtr<UMaterialInstanceDynamic>> BodyMaterials;

	UPROPERTY()
	TArray<TObjectPtr<UMaterialInstanceDynamic>> BackdropMaterials;

	TSharedPtr<FRadiciCharacterEditorState> EditorState;
	uint32 BuiltRevision = 0;
	bool bFinalPending = false;
	float SmoothedZoom = 0.0f;

	// From the last built body, for framing.
	FVector HeadCenter = FVector(0.0, 0.0, 166.0);
	float FigureHeight = 180.0f;
	float HeadHeight = 23.0f;
};
