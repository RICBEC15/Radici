#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#include "RadiciCharacter.h"
#include "RadiciLand.h"

#include "radici/sim/missions.hpp"

#include "RadiciMissionStage.generated.h"

class UCameraComponent;
class UDirectionalLightComponent;
class UExponentialHeightFogComponent;
class UInstancedStaticMeshComponent;
class UMaterialInstanceDynamic;
class UMaterialParameterCollection;
class UProceduralMeshComponent;
class URadiciFigure;
class URadiciMeadow;
class URadiciSounds;
class USceneComponent;
class USkyAtmosphereComponent;
class USkyLightComponent;
class UStaticMeshComponent;

/**
 * The world of one mission, built at runtime from its script: the land, the grass, everything the script
 * places, the people and animals, the Immortal, the sky, the sounds and the camera. It only shows; the
 * rules are in the simulation core. The models and the sounds are in Content/Era1.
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
	/** Something happened in the run: lets it be heard. */
	void Hear(const radici::sim::MissionRun& Run, const radici::sim::MissionEvent& Event);

	void SetPlayer(const FVector2D& Place, float Yaw, bool bCrouch, float Speed, float DeltaSeconds);
	/** Where a step ends: rocks and huts stop the player, who slides along them. */
	FVector2D Walk(const FVector2D& From, const FVector2D& To);
	void FollowPlayer(float ViewYaw, float ViewPitch, float DeltaSeconds);

	/** One frame of a film, Along from 0 to 1 in the shot. */
	void ShowShot(const radici::sim::FilmShot& Shot, float Along, float DeltaSeconds);

	void PlaySound(const FString& Name, float Volume = 1.0f);
	void Hush(float Seconds);
	void Pause(bool bPause);

private:
	/** What one thing of the script looks like. */
	struct FThing
	{
		USceneComponent* Group = nullptr;
		USceneComponent* Fresh = nullptr;     // goes away when it is taken...
		USceneComponent* Left = nullptr;      // ...and leaves this
		USceneComponent* Marker = nullptr;
		TArray<USceneComponent*> Layers;      // of a wall, one more each time
		int32 Used = 0;
		int32 Shown = -1;                     // what is visible now, to change it only when needed
	};
	struct FBird
	{
		UStaticMeshComponent* Body = nullptr;
		UStaticMeshComponent* Wings[2] = {nullptr, nullptr};
		FVector From = FVector::ZeroVector, To = FVector::ZeroVector, Spot = FVector::ZeroVector;
		float Way = 1.0f;                     // 1 = on the ground
		float Wait = 0.0f;
	};
	enum class EHeld : uint8 { Nothing, Staff, Spear, Digger };
	/** A person, an animal or a flock. */
	struct FBeing
	{
		USceneComponent* Group = nullptr;
		URadiciFigure* Figure = nullptr;
		UStaticMeshComponent* Held = nullptr;
		EHeld Holding = EHeld::Nothing;
		TArray<FBird> Birds;
		FVector2D Place = FVector2D::ZeroVector;
		double Yaw = 0.0, Speed = 0.0;
		float Clock = 0.0f, Voice = 4.0f;     // seconds here, and until the next sound
		float HandsUp = 0.0f;
		bool bThere = false, bFled = false;
		radici::sim::AgentMood Mood = radici::sim::AgentMood::Calm;
	};

	void Keep(USceneComponent* Component);
	USceneComponent* MakeGroup(const FVector& Location, double Yaw);
	UStaticMeshComponent* Put(USceneComponent* Group, const FString& Model, const FVector& Offset = FVector::ZeroVector, double Yaw = 0.0, const FVector& Scale = FVector::OneVector);
	/** The same, standing on the ground wherever it is. Offset in the group's space. */
	UStaticMeshComponent* Stand(USceneComponent* Group, const FString& Model, const FVector2D& Offset, double Yaw = 0.0, double Scale = 1.0);
	UInstancedStaticMeshComponent* MakeField(const FString& Model, double CullDistance, bool bShadow);
	void LayGround();
	void Dress(const radici::sim::MissionRun& Run, size_t Index, FRandomStream& Random);
	void GrowReeds(const radici::sim::MissionRun& Run, FRandomStream& Random);
	void Scatter(const radici::sim::MissionRun& Run, FRandomStream& Random);
	void Call(const radici::sim::MissionRun& Run, size_t Index, FRandomStream& Random);

	void ShowThings(const radici::sim::MissionRun& Run, float DeltaSeconds);
	void ShowBeing(const radici::sim::MissionRun& Run, size_t Index, float DeltaSeconds);
	void Direct(const radici::sim::MissionRun& Run, size_t Index, FBeing& Being, double& Facing, float DeltaSeconds);
	void ShowFlock(FBeing& Being, float DeltaSeconds);
	void HoldTool(FBeing& Being);
	void Listen(const radici::sim::MissionRun& Run, float Hour);
	void Step(const FVector& Place, double Speed, bool bSoft, float Volume);
	void SetHour(float Hour);
	void SetFilmView(const FVector& From, const FVector& Aim);
	void Surround();
	void SetWorld(const TCHAR* Name, float Value);

	UPROPERTY()
	TObjectPtr<USceneComponent> SceneRoot;
	UPROPERTY()
	TObjectPtr<USceneComponent> PlayerRoot;
	UPROPERTY()
	TObjectPtr<UProceduralMeshComponent> PlayerBody;
	UPROPERTY()
	TObjectPtr<UProceduralMeshComponent> PlayerHead;  // what only turns with the head: it need not be worked out again
	UPROPERTY()
	TObjectPtr<UCameraComponent> Camera;
	UPROPERTY()
	TObjectPtr<UDirectionalLightComponent> Sun;
	UPROPERTY()
	TObjectPtr<UDirectionalLightComponent> Moon;
	UPROPERTY()
	TObjectPtr<USkyLightComponent> Sky;
	UPROPERTY()
	TObjectPtr<USkyAtmosphereComponent> Atmosphere;
	UPROPERTY()
	TObjectPtr<UExponentialHeightFogComponent> Fog;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Dome;
	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> Water;
	UPROPERTY()
	TObjectPtr<URadiciMeadow> Meadow;
	UPROPERTY()
	TObjectPtr<URadiciSounds> Sounds;
	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> DomeLook;
	UPROPERTY()
	TObjectPtr<UMaterialParameterCollection> World;
	UPROPERTY()
	TObjectPtr<UStaticMesh> Ball;

	// Everything made for the current mission, destroyed by the next BuildWorld.
	UPROPERTY()
	TArray<TObjectPtr<USceneComponent>> Made;

	TArray<FThing> Things;
	TArray<FBeing> Beings;
	FRadiciLand Land;
	FRadiciCharacter Immortal;

	FRadiciAction Doing;        // what the player is busy with
	FVector2D DoingAt = FVector2D::ZeroVector;
	bool bDoing = false;
	FVector PlayerPlace = FVector::ZeroVector;
	double PlayerYaw = 0.0;
	double CameraAway = 380.0, CameraLift = 0.0;
	double Crouched = 0.0;
	double PassSide = 1.0, PassUntil = 0.0;  // the side on which the player goes around a stone
	bool bJustBuilt = true;
	FString ShotHeard;
	TMap<FName, float> WorldNow;
};
