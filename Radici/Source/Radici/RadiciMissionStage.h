#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "radici/sim/missions.hpp"

#include "RadiciMissionStage.generated.h"

class UCameraComponent;
class UDirectionalLightComponent;
class UExponentialHeightFogComponent;
class UHierarchicalInstancedStaticMeshComponent;
class UMaterialInstanceDynamic;
class UMaterialInterface;
class UProceduralMeshComponent;
class USceneComponent;
class USkyAtmosphereComponent;
class USkyLightComponent;
class UStaticMesh;

/**
 * The world of one mission, built at runtime from its script: the plain, the grass, everything the script
 * places, the people and animals, the Immortal, the sky and the camera. It only draws; the rules are in
 * the simulation core. The shapes are placeholders until the real models exist.
 */
UCLASS()
class RADICI_API ARadiciMissionStage : public AActor
{
	GENERATED_BODY()

public:
	ARadiciMissionStage();

	/** Clears the stage and lays out a mission. */
	void BuildWorld(const radici::sim::MissionRun& Run);
	/** Moves and shows everything as the run says. */
	void ShowRun(const radici::sim::MissionRun& Run, float DeltaSeconds);

	void SetPlayer(const FVector2D& Place, float Yaw, bool bCrouch, float Speed, float DeltaSeconds);
	/** 0 = standing, 90 = lying on the back. */
	void SetPlayerPose(bool bVisible, float LyingDegrees);
	void FollowPlayer(float ViewYaw, float ViewPitch);
	void SetFilmView(const FVector& From, const FVector& Aim);
	void SetHour(float Hour);

	double HeightAt(double X, double Y) const;

private:
	enum class EShape : uint8 { Cube, Sphere, Cylinder, Cone };

	UStaticMesh* MeshOf(EShape Shape) const;
	UMaterialInstanceDynamic* Tint(const FLinearColor& Color);
	USceneComponent* MakeGroup(const FVector& Location, float Yaw);
	void AddPart(USceneComponent* Group, EShape Shape, const FVector& Location, const FVector& SizeCm, const FLinearColor& Color, const FRotator& Rotation = FRotator::ZeroRotator);
	UHierarchicalInstancedStaticMeshComponent* MakeField(EShape Shape, const FLinearColor& Color, float CullDistance);
	void DressEntity(USceneComponent* Group, const FString& Kind, float Radius, FRandomStream& Random);
	void DressAgent(USceneComponent* Group, const FString& Kind);
	void BuildPlayer();
	void Keep(USceneComponent* Component);

	UPROPERTY()
	TObjectPtr<USceneComponent> SceneRoot;
	UPROPERTY()
	TObjectPtr<USceneComponent> PlayerRoot;
	UPROPERTY()
	TObjectPtr<UProceduralMeshComponent> PlayerBody;
	UPROPERTY()
	TObjectPtr<UCameraComponent> Camera;
	UPROPERTY()
	TObjectPtr<UDirectionalLightComponent> Sun;
	UPROPERTY()
	TObjectPtr<USkyLightComponent> Sky;
	UPROPERTY()
	TObjectPtr<USkyAtmosphereComponent> Atmosphere;
	UPROPERTY()
	TObjectPtr<UExponentialHeightFogComponent> Fog;

	UPROPERTY()
	TObjectPtr<UMaterialInterface> BaseMaterial;
	UPROPERTY()
	TObjectPtr<UStaticMesh> CubeMesh;
	UPROPERTY()
	TObjectPtr<UStaticMesh> SphereMesh;
	UPROPERTY()
	TObjectPtr<UStaticMesh> CylinderMesh;
	UPROPERTY()
	TObjectPtr<UStaticMesh> ConeMesh;
	UPROPERTY()
	TMap<FColor, TObjectPtr<UMaterialInstanceDynamic>> Tints;

	// Everything made for the current mission, destroyed by the next BuildWorld.
	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Made;
	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> EntityGroups;
	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> EntityMarkers;
	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> AgentGroups;

	TArray<FVector2D> Hills;
	FVector PlayerPlace = FVector::ZeroVector;
	float PlayerYaw = 0.0f;
	float StepPhase = 0.0f;
	float CrouchAmount = 0.0f;
	float EyeHeight = 165.0f;
};
