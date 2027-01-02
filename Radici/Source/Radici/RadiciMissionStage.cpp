#include "RadiciMissionStage.h"

#include "Radici.h"
#include "RadiciArt.h"
#include "RadiciFigure.h"
#include "RadiciMeadow.h"
#include "RadiciSounds.h"

#include "Camera/CameraComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialParameterCollection.h"
#include "Kismet/KismetMaterialLibrary.h"
#include "UObject/ConstructorHelpers.h"

#include <algorithm>

using namespace radici::sim;

namespace
{
	constexpr double CameraDistance = 380.0;   // cm behind the player
	constexpr double DomeRadius = 6.2e5;       // beyond the far hills
	constexpr float NearSound = 1800.0f, VoiceSound = 6000.0f, FarSound = 26000.0f;  // how far sounds carry, cm

	FString ToString(const std::string& Utf8)
	{
		return FString(UTF8_TO_TCHAR(Utf8.c_str()));
	}

	FVector2D At(const MissionPos& Place)
	{
		return FVector2D(Place.x, Place.y);
	}

	double YawTo(const FVector2D& Way)
	{
		return FMath::RadiansToDegrees(FMath::Atan2(Way.Y, Way.X));
	}

	double Soft(double From, double To, double X)
	{
		return FMath::SmoothStep(From, To, X);
	}

	bool IsTaken(const std::string& Kind)
	{
		return Kind == "branch" || Kind == "grass" || Kind == "root" || Kind == "mussel" || Kind == "reed_ring" || Kind == "digging_stick" || Kind == "berry_dark" || Kind == "berry_pale";
	}

	// What it sounds like when the work on a thing is done.
	const TCHAR* SoundOf(const std::string& Kind)
	{
		if (Kind == "water") return TEXT("drink");
		if (Kind == "berry_dark" || Kind == "berry_pale") return TEXT("take_berry");
		if (Kind == "branch" || Kind == "reed_broken") return TEXT("take_branch");
		if (Kind == "grass") return TEXT("take_grass");
		if (Kind == "root") return TEXT("take_root");
		if (Kind == "mussel") return TEXT("take_mussel");
		if (Kind == "reed_ring") return TEXT("take_small");
		if (Kind == "digging_stick") return TEXT("take_stick");
		if (Kind == "windbreak") return TEXT("build_wall");
		if (Kind == "flat_stone") return TEXT("place_stone");
		return TEXT("body_rustle");
	}
}

ARadiciMissionStage::ARadiciMissionStage()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);
	PlayerRoot = CreateDefaultSubobject<USceneComponent>(TEXT("PlayerRoot"));
	PlayerRoot->SetupAttachment(SceneRoot);
	PlayerBody = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("PlayerBody"));
	PlayerBody->SetupAttachment(PlayerRoot);
	PlayerBody->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	PlayerHead = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("PlayerHead"));
	PlayerHead->SetupAttachment(PlayerBody);
	PlayerHead->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Meadow = CreateDefaultSubobject<URadiciMeadow>(TEXT("Meadow"));
	Meadow->SetupAttachment(SceneRoot);
	Sounds = CreateDefaultSubobject<URadiciSounds>(TEXT("Sounds"));

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SceneRoot);
	Camera->SetFieldOfView(75.0f);
	// The exposure follows the hour and nothing else: night must look like night, not like a grey afternoon.
	Camera->PostProcessSettings.bOverride_AutoExposureMinBrightness = true;
	Camera->PostProcessSettings.bOverride_AutoExposureMaxBrightness = true;
	Camera->PostProcessSettings.bOverride_ColorSaturation = true;
	Camera->PostProcessSettings.bOverride_MotionBlurAmount = true;
	Camera->PostProcessSettings.MotionBlurAmount = 0.0f;

	Sun = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("Sun"));
	Sun->SetupAttachment(SceneRoot);
	Sun->SetMobility(EComponentMobility::Movable);
	Sun->SetAtmosphereSunLight(true);
	Sun->SetForwardShadingPriority(1);
	Moon = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("Moon"));
	Moon->SetupAttachment(SceneRoot);
	Moon->SetMobility(EComponentMobility::Movable);
	Moon->SetAtmosphereSunLight(true);
	Moon->SetAtmosphereSunLightIndex(1);
	Moon->SetLightColor(FLinearColor(0.60f, 0.74f, 1.0f));
	Moon->SetAtmosphereSunDiskColorScale(FLinearColor(0.004f, 0.004f, 0.004f));
	Moon->SetRelativeRotation(FRotator(-40.0, 128.0, 0.0));
	Atmosphere = CreateDefaultSubobject<USkyAtmosphereComponent>(TEXT("Atmosphere"));
	Atmosphere->SetupAttachment(SceneRoot);
	Sky = CreateDefaultSubobject<USkyLightComponent>(TEXT("Sky"));
	Sky->SetupAttachment(SceneRoot);
	Sky->SetMobility(EComponentMobility::Movable);
	Sky->bRealTimeCapture = true;
	Fog = CreateDefaultSubobject<UExponentialHeightFogComponent>(TEXT("Fog"));
	Fog->SetupAttachment(SceneRoot);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Plane(TEXT("/Engine/BasicShapes/Plane.Plane"));
	Ball = Sphere.Object;
	Dome = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Dome"));
	Dome->SetupAttachment(SceneRoot);
	Dome->SetStaticMesh(Sphere.Object);
	Dome->SetRelativeScale3D(FVector(DomeRadius / 50.0));
	Dome->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Dome->SetCastShadow(false);
	Dome->bAffectDynamicIndirectLighting = false;
	Dome->bAffectDistanceFieldLighting = false;
	Dome->bVisibleInRayTracing = false;
	Water = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Water"));
	Water->SetupAttachment(SceneRoot);
	Water->SetStaticMesh(Plane.Object);
	Water->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Water->SetCastShadow(false);
	Water->bAffectDistanceFieldLighting = false;
}

// ---------------------------------------------------------------------------
// Building
// ---------------------------------------------------------------------------
void ARadiciMissionStage::Keep(USceneComponent* Component)
{
	Component->RegisterComponent();
	Made.Add(Component);
}

USceneComponent* ARadiciMissionStage::MakeGroup(const FVector& Location, double Yaw)
{
	USceneComponent* Group = NewObject<USceneComponent>(this);
	Group->SetupAttachment(SceneRoot);
	Group->SetRelativeLocationAndRotation(Location, FRotator(0.0, Yaw, 0.0));
	Keep(Group);
	return Group;
}

UStaticMeshComponent* ARadiciMissionStage::Put(USceneComponent* Group, const FString& Model, const FVector& Offset, double Yaw, const FVector& Scale)
{
	UStaticMeshComponent* Part = NewObject<UStaticMeshComponent>(this);
	Part->SetupAttachment(Group);
	Part->SetStaticMesh(RadiciArt::Model(Model));
	Part->SetRelativeTransform(FTransform(FRotator(0.0, Yaw, 0.0), Offset, Scale));
	// Only big things are in the way, of the player and of the camera.
	const bool bSolid = Model.StartsWith(TEXT("Rock")) || Model.StartsWith(TEXT("Hut")) || Model == TEXT("Ledge") || Model == TEXT("LoneStone");
	Part->SetCollisionEnabled(bSolid ? ECollisionEnabled::QueryOnly : ECollisionEnabled::NoCollision);
	Part->SetCollisionResponseToAllChannels(ECR_Block);
	// Leaves sway, their shadows stay: redrawing them in every picture costs more than it shows.
	Part->ShadowCacheInvalidationBehavior = EShadowCacheInvalidationBehavior::Rigid;
	Keep(Part);
	return Part;
}

UStaticMeshComponent* ARadiciMissionStage::Stand(USceneComponent* Group, const FString& Model, const FVector2D& Offset, double Yaw, double Scale)
{
	const FVector Place = Group->GetComponentTransform().TransformPosition(FVector(Offset, 0.0));
	return Put(Group, Model, FVector(Offset, Land.HeightAt(Place.X, Place.Y) - Group->GetComponentLocation().Z), Yaw, FVector(Scale));
}

UInstancedStaticMeshComponent* ARadiciMissionStage::MakeField(const FString& Model, double CullDistance, bool bShadow)
{
	UHierarchicalInstancedStaticMeshComponent* Field = NewObject<UHierarchicalInstancedStaticMeshComponent>(this);
	Field->SetupAttachment(SceneRoot);
	Field->SetStaticMesh(RadiciArt::Model(Model));
	Field->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Field->SetCastShadow(bShadow);
	Field->SetCullDistances(static_cast<int32>(CullDistance * 0.8), static_cast<int32>(CullDistance));
	Field->ShadowCacheInvalidationBehavior = EShadowCacheInvalidationBehavior::Rigid;
	Field->SetVisibleInRayTracing(false);
	Keep(Field);
	return Field;
}

void ARadiciMissionStage::BuildWorld(const MissionRun& Run)
{
	for (USceneComponent* Component : Made)
	{
		if (Component)
		{
			Component->DestroyComponent();
		}
	}
	Made.Reset();
	Things.Reset();
	Beings.Reset();
	Hush(0.5f);
	ShotHeard.Reset();
	bJustBuilt = true;
	if (!DomeLook)
	{
		DomeLook = UMaterialInstanceDynamic::Create(RadiciArt::Material(TEXT("M_Sky")), this);
		Dome->SetMaterial(0, DomeLook);
		Water->SetMaterial(0, RadiciArt::Material(TEXT("M_Water")));
		World = LoadObject<UMaterialParameterCollection>(nullptr, TEXT("/Game/Era1/Materials/MPC_World.MPC_World"));
		Immortal.BuildSaved(*PlayerBody, *PlayerHead);
	}

	const double Start = FPlatformTime::Seconds();
	FRandomStream Random(static_cast<int32>(contentId(Run.def().id)));
	Land.Plan(Run);
	LayGround();
	for (size_t Index = 0; Index < Run.entities().size(); ++Index)
	{
		Dress(Run, Index, Random);
	}
	GrowReeds(Run, Random);
	Scatter(Run, Random);
	for (size_t Index = 0; Index < Run.agents().size(); ++Index)
	{
		Call(Run, Index, Random);
	}
	Meadow->Plant(Land, static_cast<int32>(contentId(Run.def().id)));
	UE_LOG(LogRadici, Display, TEXT("Stage %s: %d parts in %.0f ms"), *ToString(Run.def().id), Made.Num(), 1000.0 * (FPlatformTime::Seconds() - Start));
}

void ARadiciMissionStage::LayGround()
{
	UMaterialInterface* Look = RadiciArt::Material(TEXT("M_Ground"));
	for (const FRadiciGroundPiece& Piece : Land.Cut())
	{
		UProceduralMeshComponent* Ground = NewObject<UProceduralMeshComponent>(this);
		Ground->SetupAttachment(SceneRoot);
		Ground->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Ground->SetCastShadow(false);
		Keep(Ground);
		Ground->CreateMeshSection_LinearColor(0, Piece.Points, Piece.Triangles, Piece.Normals, TArray<FVector2D>(), Piece.Paint, TArray<FProcMeshTangent>(), false, false);
		Ground->SetMaterial(0, Look);
	}
	Water->SetVisibility(Land.IsWet());
	Water->SetRelativeLocation(FVector(0.0, 0.0, FRadiciLand::WaterLevel));
	// The ground draws its own shore; where there is no water, it stays far below everything.
	SetWorld(TEXT("Water"), Land.IsWet() ? static_cast<float>(FRadiciLand::WaterLevel) : -1.0e6f);
	Water->SetRelativeScale3D(FVector((Land.GetHalfSize() + 4000.0) / 50.0, (Land.GetHalfSize() + 4000.0) / 50.0, 1.0));
	USceneComponent* Far = MakeGroup(FVector(0.0, 0.0, 0.0), 0.0);
	Put(Far, TEXT("Horizon"))->SetCastShadow(false);
}

// What each thing of the script looks like. Things lie on the land as it is there.
void ARadiciMissionStage::Dress(const MissionRun& Run, size_t Index, FRandomStream& Random)
{
	const MissionEntity& Entity = Run.entities()[Index];
	const MissionEntityDef& Def = Run.def().entities[Entity.def];
	const std::string& Kind = Def.kind;
	const FVector2D Place = At(Entity.at);
	const double R = Def.radius, Ground = Land.HeightAt(Place.X, Place.Y);

	// Tracks point to the next ones.
	const auto SameTrail = [&](size_t Other) { return Other < Run.entities().size() && Run.entities()[Other].def == Entity.def; };
	double Yaw = Random.FRandRange(0.0f, 360.0f);
	if (Def.ordered)
	{
		Yaw = SameTrail(Index + 1) ? YawTo(At(Run.entities()[Index + 1].at) - Place) : Index > 0 && SameTrail(Index - 1) ? YawTo(Place - At(Run.entities()[Index - 1].at)) : Yaw;
	}
	if (Kind == "stone" || Kind == "flat_stone" || Kind == "hollow_dry" || Kind == "windbreak")
	{
		Yaw = 0.0;
	}
	FThing Thing;
	Thing.Used = Entity.used;  // after a checkpoint some of the work is already done
	Thing.Group = MakeGroup(FVector(Place, Ground), Yaw);
	double Hover = 55.0;
	const auto OneOf = [&Random](const TCHAR* Name, int32 Count) { return FString::Printf(TEXT("%s%d"), Name, 1 + Random.RandHelper(Count)); };
	const auto Wall = [&]()
	{
		for (int32 Layer = 1; Layer <= 3; ++Layer)
		{
			USceneComponent* Part = Put(Thing.Group, FString::Printf(TEXT("Windbreak%d"), Layer), FVector(Kind == "windbreak" ? 0.0 : 260.0, 0.0, 0.0));
			Thing.Layers.Add(Part);
		}
	};

	if (Kind == "stone")
	{
		Put(Thing.Group, TEXT("LoneStone"));
	}
	else if (Kind == "flat_stone")
	{
		Put(Thing.Group, TEXT("FlatStone"));
		// The gifts: berries and roots the first time, shells the second.
		USceneComponent* Berries = Put(Thing.Group, TEXT("BerriesDark"), FVector(-60.0, 10.0, 47.0), 30.0, FVector(0.34, 0.34, 0.10));
		USceneComponent* Shells = Put(Thing.Group, TEXT("Mussels"), FVector(-50.0, -6.0, 49.0), 75.0, FVector(0.75));
		Thing.Layers = {Berries, Shells};
		Hover = 110.0;
	}
	else if (Kind == "boulder")
	{
		// A ring of rocks with room in the middle: cover from every side.
		for (int32 Rock = 0; Rock < 5; ++Rock)
		{
			const double Angle = (Rock + Random.FRandRange(-0.12f, 0.12f)) * UE_DOUBLE_TWO_PI / 5.0;
			Stand(Thing.Group, OneOf(TEXT("Rock"), 4), FVector2D(FMath::Cos(Angle), FMath::Sin(Angle)) * R * 0.82, Random.FRandRange(0.0f, 360.0f), Random.FRandRange(0.72f, 1.02f));
		}
	}
	else if (Kind == "water")
	{
		Hover = FRadiciLand::WaterLevel + 55.0 - Ground;
	}
	else if (Kind == "mud" || Kind == "hollow_wet")
	{
		for (int32 Patch = 0; Patch < 9; ++Patch)
		{
			const double Angle = Patch * 2.4, Out = Patch ? R * (0.35 + 0.06 * Patch) : 0.0;
			Stand(Thing.Group, Patch % 2 ? TEXT("MudPatch") : TEXT("MudPatch2"), FVector2D(FMath::Cos(Angle), FMath::Sin(Angle)) * Out, Random.FRandRange(0.0f, 360.0f), Random.FRandRange(1.3f, 1.9f));
		}
		Hover = 70.0;
	}
	else if (Kind == "fork")
	{
		Put(Thing.Group, TEXT("MudFork"), FVector::ZeroVector, -Yaw);
	}
	else if (Kind == "trampled_grass")
	{
		Put(Thing.Group, TEXT("TrampledGrass"));
	}
	else if (Kind == "hollow_dry")
	{
		Put(Thing.Group, TEXT("Ledge"));
		// In the first mission its open side gets closed; in the second the wall is a thing of its own.
		const bool bOwnWall = std::none_of(Run.def().entities.begin(), Run.def().entities.end(), [](const MissionEntityDef& Other) { return Other.kind == "windbreak"; });
		if (bOwnWall)
		{
			Wall();
		}
		Hover = 90.0;
	}
	else if (Kind == "windbreak")
	{
		Wall();
		Hover = 120.0;
	}
	else if (Kind == "branch")
	{
		Thing.Fresh = Put(Thing.Group, OneOf(TEXT("Branch"), 3));
	}
	else if (Kind == "grass")
	{
		Thing.Fresh = Put(Thing.Group, TEXT("DryGrass"));
		Thing.Left = Put(Thing.Group, TEXT("PulledGrass"));
		Hover = 105.0;
	}
	else if (Kind == "berry_dark" || Kind == "berry_pale")
	{
		const bool bDark = Kind == "berry_dark";
		const double Size = Random.FRandRange(0.9f, 1.15f);
		Put(Thing.Group, bDark ? TEXT("BushDark") : TEXT("BushPale"), FVector::ZeroVector, 0.0, FVector(Size));
		Thing.Fresh = Put(Thing.Group, bDark ? TEXT("BerriesDark") : TEXT("BerriesPale"), FVector::ZeroVector, 0.0, FVector(Size));
		Hover = 125.0;
	}
	else if (Kind == "root")
	{
		Thing.Fresh = Put(Thing.Group, TEXT("RootPlant"));
		Thing.Left = Put(Thing.Group, TEXT("DugHole"));
	}
	else if (Kind == "mussel")
	{
		Thing.Fresh = Put(Thing.Group, TEXT("Mussels"));
		Put(Thing.Group, TEXT("Pebbles"));
	}
	else if (Kind == "sign")
	{
		Put(Thing.Group, TEXT("PrintsAdult"), FVector(0.0, 0.0, 0.5));
	}
	else if (Kind == "print_small" || Kind == "sign_child")
	{
		Put(Thing.Group, TEXT("PrintsChild"), FVector(0.0, 0.0, 0.5));
	}
	else if (Kind == "reed_broken")
	{
		Put(Thing.Group, TEXT("ReedsBroken"));
		Hover = 110.0;
	}
	else if (Kind == "reed_ring")
	{
		Thing.Fresh = Put(Thing.Group, TEXT("ReedRing"), FVector(0.0, 0.0, 1.0));
		Hover = 35.0;
	}
	else if (Kind == "digging_stick")
	{
		Thing.Fresh = Put(Thing.Group, TEXT("DiggingStick"), FVector(0.0, 0.0, 1.0));
		Hover = 40.0;
	}
	else if (Kind == "camp")
	{
		// Shelters with their backs to the wind, open towards the middle.
		const auto Around = [&](const TCHAR* Model, double Angle, double Out, double Turn)
		{
			const double Way = FMath::DegreesToRadians(Angle - Yaw);
			Stand(Thing.Group, Model, FVector2D(FMath::Cos(Way), FMath::Sin(Way)) * Out, Angle - Yaw + 180.0 + Turn);
		};
		Around(TEXT("HutHide"), -128.0, 930.0, 8.0);
		Around(TEXT("HutBrush"), -74.0, 980.0, -12.0);
		Around(TEXT("HutBrush"), -186.0, 1010.0, 20.0);
		Around(TEXT("HideFrame"), -35.0, 820.0, 65.0);
		Around(TEXT("CampThings"), -120.0, 300.0, 0.0);
	}

	Thing.Marker = MakeGroup(FVector(Place, Ground + Hover), 0.0);
	UStaticMeshComponent* Spark = NewObject<UStaticMeshComponent>(this);
	Spark->SetupAttachment(Thing.Marker);
	Spark->SetStaticMesh(Ball);
	Spark->SetMaterial(0, RadiciArt::Material(TEXT("M_Spark")));
	Spark->SetRelativeScale3D(FVector(0.13));
	Spark->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Spark->SetCastShadow(false);
	Keep(Spark);
	Things.Add(MoveTemp(Thing));
}

void ARadiciMissionStage::GrowReeds(const MissionRun& Run, FRandomStream& Random)
{
	UInstancedStaticMeshComponent* Reeds[] = {MakeField(TEXT("Reeds1"), 26000.0, true), MakeField(TEXT("Reeds2"), 26000.0, true), MakeField(TEXT("Reeds3"), 26000.0, true)};
	TArray<FTransform> Clumps[3];
	const auto Plant = [&](double X, double Y, double Size)
	{
		Clumps[Random.RandHelper(3)].Add(FTransform(FRotator(0.0, Random.FRandRange(0.0f, 360.0f), 0.0), FVector(X, Y, Land.HeightAt(X, Y) - 4.0), FVector(Size, Size, Size * Random.FRandRange(0.9f, 1.12f))));
	};
	for (const MissionEntity& Entity : Run.entities())
	{
		const MissionEntityDef& Def = Run.def().entities[Entity.def];
		if (Def.kind != "reeds" && Def.kind != "reeds_edge")
		{
			continue;
		}
		for (int32 Clump = 0; Clump < 84; ++Clump)
		{
			const double Angle = Random.FRandRange(0.0f, UE_TWO_PI);
			// Thick at the edge, thin in the middle, so the player can still see out.
			const double Out = Def.radius * FMath::Sqrt(Random.FRandRange(0.10f, 1.18f));
			Plant(Entity.at.x + Out * FMath::Cos(Angle), Entity.at.y + Out * FMath::Sin(Angle), Random.FRandRange(0.72f, 1.05f));
		}
	}
	// Along the banks, in groups.
	const double Half = Land.GetHalfSize();
	for (int32 Group = 0; Land.IsWet() && Group < 260; ++Group)
	{
		const FVector2D Middle(Random.FRandRange(-Half, Half), Random.FRandRange(-Half, Half));
		const double Away = Land.WaterAway(Middle.X, Middle.Y);
		if (Away > 3500.0)
		{
			continue;
		}
		// Slide down to the edge of the water.
		FVector2D Edge = Middle;
		for (int32 Try = 0; Try < 12 && FMath::Abs(Land.WaterAway(Edge.X, Edge.Y) - 40.0) > 40.0; ++Try)
		{
			const double Here = Land.WaterAway(Edge.X, Edge.Y);
			const FVector2D Slope(Land.WaterAway(Edge.X + 20.0, Edge.Y) - Here, Land.WaterAway(Edge.X, Edge.Y + 20.0) - Here);
			Edge -= Slope.GetSafeNormal() * (Here - 40.0) * 0.8;
		}
		const bool bInTheWay = std::any_of(Run.entities().begin(), Run.entities().end(), [&](const MissionEntity& Entity) { return FVector2D::Distance(At(Entity.at), Edge) < 900.0 + Run.def().entities[Entity.def].radius; });
		for (int32 Clump = 0; !bInTheWay && Clump < 9; ++Clump)
		{
			const FVector2D Spot = Edge + FVector2D(Random.FRandRange(-240.0f, 240.0f), Random.FRandRange(-240.0f, 240.0f));
			if (FMath::Abs(Land.WaterAway(Spot.X, Spot.Y)) < 110.0)
			{
				Plant(Spot.X, Spot.Y, Random.FRandRange(0.5f, 0.85f));
			}
		}
	}
	for (int32 Kind = 0; Kind < 3; ++Kind)
	{
		Reeds[Kind]->AddInstances(Clumps[Kind], false);
	}
}

// What is there only because a plain is never empty. Never near anything that matters.
void ARadiciMissionStage::Scatter(const MissionRun& Run, FRandomStream& Random)
{
	const double Half = Land.GetHalfSize();
	const auto Clear = [&](const FVector2D& Spot, double Room)
	{
		for (const MissionEntity& Entity : Run.entities())
		{
			if (FVector2D::Distance(At(Entity.at), Spot) < Room + Run.def().entities[Entity.def].radius)
			{
				return false;
			}
		}
		for (const MissionAgentDef& Agent : Run.def().agents)
		{
			for (const MissionPos& Point : Agent.path)
			{
				if (FVector2D::Distance(At(Point), Spot) < Room)
				{
					return false;
				}
			}
		}
		return Spot.Size() > Room && Land.WaterAway(Spot.X, Spot.Y) > 150.0;
	};
	const auto Somewhere = [&]() { return FVector2D(Random.FRandRange(-Half, Half), Random.FRandRange(-Half, Half)) * 1.08; };

	struct FKind
	{
		const TCHAR* Model;
		int32 Count;
		double Room, Cull, Small, Large;
		bool bShadow;
		int32 Group;  // how many stand together
	};
	const double Area = FMath::Square(Half / 36000.0);
	const auto Many = [Area](int32 Count) { return FMath::Max(FMath::RoundToInt32(Count * Area), Count / 5); };
	const FKind Kinds[] = {
		{TEXT("TreeBare"), Many(34), 2600.0, 1.0e6, 0.8, 1.25, true, 2},
		{TEXT("TreeLeaves"), Many(46), 2600.0, 1.0e6, 0.75, 1.2, true, 3},
		{TEXT("Rock1"), Many(18), 1300.0, 60000.0, 0.25, 0.75, true, 2},
		{TEXT("Rock2"), Many(18), 1300.0, 60000.0, 0.22, 0.7, true, 2},
		{TEXT("Heather"), Many(620), 260.0, 9000.0, 0.8, 1.5, false, 9},
		{TEXT("Pebbles"), Many(190), 200.0, 6000.0, 0.8, 1.6, false, 3}};
	for (const FKind& Kind : Kinds)
	{
		TArray<FTransform> Places;
		FVector2D Middle = Somewhere();
		for (int32 Index = 0, Tries = 0; Index < Kind.Count && Tries < Kind.Count * 8; ++Tries)
		{
			const bool bFirst = Places.Num() % Kind.Group == 0;
			const double Spread = Kind.Group > 6 ? 420.0 : 900.0;
			const FVector2D Spot = bFirst ? Somewhere() : Middle + FVector2D(Random.FRandRange(-Spread, Spread), Random.FRandRange(-Spread, Spread));
			if (!Clear(Spot, Kind.Room))
			{
				continue;
			}
			Middle = bFirst ? Spot : Middle;
			++Index;
			Places.Add(FTransform(FRotator(0.0, Random.FRandRange(0.0f, 360.0f), 0.0), FVector(Spot, Land.HeightAt(Spot.X, Spot.Y) - 3.0), FVector(Random.FRandRange(Kind.Small, Kind.Large))));
		}
		MakeField(Kind.Model, Kind.Cull, Kind.bShadow)->AddInstances(Places, false);
	}
}

// Brings in a person, an animal or a flock.
void ARadiciMissionStage::Call(const MissionRun& Run, size_t Index, FRandomStream& Random)
{
	const MissionAgent& Agent = Run.agents()[Index];
	const MissionAgentDef& Def = Run.def().agents[Agent.def];
	FBeing Being;
	Being.Group = MakeGroup(FVector(At(Agent.at), 0.0), 0.0);
	Being.Place = At(Agent.at);
	Being.Yaw = Def.path.size() > 1 ? YawTo(At(Def.path[1]) - At(Def.path[0])) : 180.0;
	Being.Clock = Random.FRandRange(0.0f, 9.0f);
	Being.Voice = Random.FRandRange(2.0f, 7.0f);
	Being.Group->SetVisibility(false, true);
	if (Def.kind == "bird")
	{
		for (int32 Each = 0; Each < 7; ++Each)
		{
			FBird Bird;
			Bird.Spot = FVector(Random.FRandRange(-260.0f, 260.0f), Random.FRandRange(-260.0f, 260.0f), 0.0);
			Bird.To = Bird.From = FVector(Being.Place, 0.0) + Bird.Spot;
			Bird.Wait = Random.FRandRange(0.0f, 3.0f);
			Bird.Body = Put(Being.Group, TEXT("BirdBody"), FVector::ZeroVector, Random.FRandRange(0.0f, 360.0f), FVector(1.15));
			for (int32 Side = 0; Side < 2; ++Side)
			{
				Bird.Wings[Side] = Put(Being.Group, TEXT("BirdWing"));
				Bird.Wings[Side]->AttachToComponent(Bird.Body, FAttachmentTransformRules::KeepRelativeTransform);
				Bird.Wings[Side]->SetRelativeTransform(FTransform(FRotator::ZeroRotator, FVector(1.5, Side ? 2.0 : -2.0, 8.5), FVector(1.0, Side ? -1.0 : 1.0, 1.0)));
			}
			Being.Birds.Add(Bird);
		}
		Beings.Add(MoveTemp(Being));
		return;
	}

	const bool bHyena = Def.kind == "hyena", bOru = Def.kind == "oru", bChild = Def.kind == "child";
	const FString Model = bHyena ? TEXT("Hyena") : bOru ? TEXT("Oru") : bChild ? (Def.character == "C026" ? TEXT("Hollo") : TEXT("Child")) : Def.id == "gatherer" ? TEXT("Gatherer") : TEXT("Hunter");
	Being.Figure = NewObject<URadiciFigure>(this);
	Being.Figure->SetupAttachment(Being.Group);
	Being.Figure->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Keep(Being.Figure);
	if (!Being.Figure->Become(Model, bHyena))
	{
		Being.Figure = nullptr;
	}
	else
	{
		const double Size = Def.id == "child_small" ? 0.86 : Def.id == "hyena_lame" ? 0.94 : 1.0;
		Being.Figure->SetRelativeScale3D(FVector(Size));
	}
	Being.Holding = bOru ? EHeld::Staff : Def.id == "young_hunter" ? EHeld::Spear : Def.id == "gatherer" ? EHeld::Digger : EHeld::Nothing;
	if (Being.Holding != EHeld::Nothing)
	{
		Being.Held = Put(Being.Group, Being.Holding == EHeld::Staff ? TEXT("Staff") : Being.Holding == EHeld::Spear ? TEXT("Spear") : TEXT("DiggingStick"));
	}
	Beings.Add(MoveTemp(Being));
}

// ---------------------------------------------------------------------------
// Every frame of a mission
// ---------------------------------------------------------------------------
void ARadiciMissionStage::ShowRun(const MissionRun& Run, float DeltaSeconds)
{
	const float Hour = static_cast<float>(Run.clockMs()) / kMissionMsPerTick;
	ShowThings(Run, DeltaSeconds);
	for (size_t Index = 0; Index < Run.agents().size(); ++Index)
	{
		ShowBeing(Run, Index, DeltaSeconds);
	}

	// What the player's hands are doing.
	Doing = FRadiciAction();
	const size_t Busy = Run.promptEntity();
	bDoing = Busy != SIZE_MAX && Run.promptProgress().raw > 0;
	if (bDoing)
	{
		const MissionEntity& Entity = Run.entities()[Busy];
		const std::string& Kind = Run.def().entities[Entity.def].kind;
		DoingAt = At(Entity.at);
		if (Kind == "berry_dark" || Kind == "berry_pale" || Kind == "reed_broken" || Kind == "windbreak")
		{
			Doing.Build = 1.0f;
		}
		else if (Kind == "flat_stone")
		{
			Doing.Crouch = 0.75f;
			for (int32 Side = 0; Side < 2; ++Side)
			{
				Doing.Hand[Side] = FVector(62.0, Side ? 11.0 : -11.0, 58.0);
				Doing.Reach[Side] = 1.0f;
			}
		}
		else if (Kind == "root" && Run.def().id != "e1-m01")
		{
			Doing.Dig = 1.0f;
		}
		else
		{
			Doing.Work = 1.0f;
		}
	}
	else if (Run.hidden())
	{
		Doing.Crouch = 0.9f;  // hidden and still: head down, without having to press anything
	}
	SetHour(Hour);
	Listen(Run, Hour);
}

void ARadiciMissionStage::ShowThings(const MissionRun& Run, float DeltaSeconds)
{
	const FVector2D Player = At(Run.player());
	const std::string& Phase = Run.phase().id;
	const double Seconds = GetWorld()->GetTimeSeconds();
	for (int32 Index = 0; Index < Things.Num(); ++Index)
	{
		const MissionEntity& Entity = Run.entities()[Index];
		const MissionEntityDef& Def = Run.def().entities[Entity.def];
		FThing& Thing = Things[Index];
		const bool bThere = Run.entityPresent(Index);
		const bool bTaken = Def.uses > 0 && Entity.used >= Def.uses && IsTaken(Def.kind);

		// How much of a wall stands, or what lies on the stone.
		int32 Standing = Entity.used;
		if (Def.kind == "windbreak")
		{
			// A gust takes most of it until it is mended.
			Standing = Entity.used == 0 ? 0 : Entity.used == 1 ? 2 : Entity.used == 2 && Phase == "wind" ? 1 : 3;
		}
		if (Def.kind == "flat_stone")
		{
			Standing = Entity.used >= 2 ? 2 : Entity.used == 1 && Phase != "again" ? 1 : 0;
			for (const FBeing& Being : Beings)
			{
				Standing = Standing == 1 && Being.bFled ? 0 : Standing;  // the hunter takes everything
			}
		}
		const int32 Shown = (bThere ? 1 : 0) | (bTaken ? 2 : 0) | (Standing << 2);
		if (Shown != Thing.Shown)
		{
			Thing.Shown = Shown;
			Thing.Group->SetVisibility(bThere, true);
			if (Thing.Fresh)
			{
				Thing.Fresh->SetVisibility(bThere && !bTaken, true);
			}
			if (Thing.Left)
			{
				Thing.Left->SetVisibility(bThere && bTaken, true);
			}
			for (int32 Layer = 0; Layer < Thing.Layers.Num(); ++Layer)
			{
				Thing.Layers[Layer]->SetVisibility(bThere && (Def.kind == "flat_stone" ? Layer + 1 == Standing : Layer < Standing), true);
			}
		}
		if (Entity.used > Thing.Used)
		{
			const FVector Place(At(Entity.at), Land.HeightAt(Entity.at.x, Entity.at.y) + 40.0);
			Sounds->PlayAt(SoundOf(Def.kind), FVector::DistSquared2D(Place, PlayerPlace) < FMath::Square(900.0) ? PlayerPlace + FVector(0.0, 0.0, 60.0) : Place, 0.9f, NearSound);
			if (!Thing.Layers.IsEmpty() && Def.kind != "flat_stone")
			{
				Sounds->PlayAt(Entity.used >= 3 ? TEXT("close_hollow") : TEXT("build_wall"), Place, 0.9f, NearSound);
			}
		}
		Thing.Used = Entity.used;
		const double Away = FVector2D::Distance(Player, At(Entity.at));
		const bool bMark = Away < 3000.0 && Run.entityUsable(Index);
		if (bMark != Thing.Marker->IsVisible())
		{
			Thing.Marker->SetVisibility(bMark, true);
		}
		if (bMark)
		{
			Thing.Marker->GetChildComponent(0)->SetRelativeLocation(FVector(0.0, 0.0, 5.0 * FMath::Sin(Seconds * 1.9 + Index)));
		}
	}
}

void ARadiciMissionStage::ShowBeing(const MissionRun& Run, size_t Index, float DeltaSeconds)
{
	const MissionAgent& Agent = Run.agents()[Index];
	const MissionAgentDef& Def = Run.def().agents[Agent.def];
	FBeing& Being = Beings[Index];
	const bool bThere = Run.agentPresent(Index);
	const bool bArrives = bThere && !Being.bThere;
	if (bThere != Being.bThere || bArrives)
	{
		Being.Group->SetVisibility(bThere, true);
		Being.bThere = bThere;
	}
	if (!bThere)
	{
		return;
	}
	Being.Clock += DeltaSeconds;

	FVector2D Target = At(Agent.at);
	const FVector2D Player(PlayerPlace);
	const FVector2D Ahead(FMath::Cos(FMath::DegreesToRadians(PlayerYaw)), FMath::Sin(FMath::DegreesToRadians(PlayerYaw)));
	const auto Found = Def.behaviourIn.find(Run.phase().id);
	const AgentBehaviour Behaviour = Found == Def.behaviourIn.end() ? Def.behaviour : Found->second;
	const bool bHand = Behaviour == AgentBehaviour::Follow && FVector2D::Distance(Target, Player) < 480.0;
	if (bHand)
	{
		Target = Player + FVector2D(Ahead.Y, -Ahead.X) * 43.0 - Ahead * 12.0;  // at the left side of the player
	}
	const FVector2D Before = Being.Place;
	// Hand in hand there is no lagging behind.
	const float Haste = bHand && FVector2D::Distance(Before, Target) < 160.0 ? 22.0f : 8.0f;
	Being.Place = bArrives || FVector2D::Distance(Before, Target) > 1500.0 ? Target : FMath::Vector2DInterpTo(Before, Target, DeltaSeconds, Haste);
	const FVector2D Moved = Being.Place - Before;
	const double Speed = bArrives || DeltaSeconds <= 0.0f ? 0.0 : FMath::Min(Moved.Size() / DeltaSeconds, 760.0);
	Being.Speed = FMath::FInterpTo(Being.Speed, Speed, static_cast<double>(DeltaSeconds), 9.0);

	if (!Being.Birds.IsEmpty())
	{
		ShowFlock(Being, DeltaSeconds);
		return;
	}
	if (!Being.Figure)
	{
		return;
	}
	double Facing = Being.Speed > 22.0 && Moved.SizeSquared() > 1.0e-4 ? YawTo(Moved) : Being.Yaw;
	if (bHand)
	{
		Facing = PlayerYaw;
	}
	FRadiciPuppet& Puppet = Being.Figure->Puppet;
	Puppet.Action = FRadiciAction();
	Puppet.Action.Speed = static_cast<float>(Being.Speed / Being.Figure->GetRelativeScale3D().X);
	Direct(Run, Index, Being, Facing, DeltaSeconds);
	Being.Mood = Agent.mood;
	Being.Yaw = bArrives ? Facing : FMath::FInterpTo(Being.Yaw, Being.Yaw + FRotator::NormalizeAxis(Facing - Being.Yaw), static_cast<double>(DeltaSeconds), 6.5);
	Being.Group->SetWorldLocationAndRotation(FVector(Being.Place, Land.FootingAt(Being.Place.X, Being.Place.Y)), FRotator(0.0, Being.Yaw, 0.0));
	if (bHand)
	{
		// The player's hand is waiting for his.
		const FVector Hand = PlayerRoot->GetComponentTransform().TransformPosition(Immortal.Palm(0));
		Puppet.Action.Hand[1] = Being.Figure->GetComponentTransform().InverseTransformPosition(Hand) - FVector(0.0, 0.0, 4.0);
		Puppet.Action.Reach[1] = 1.0f;
	}
	if (bArrives)
	{
		Puppet.Snap();
	}
	Being.Figure->Live(DeltaSeconds);
	HoldTool(Being);
	const double Near = FVector2D::Distance(Being.Place, Player);
	if (Puppet.Footfalls() > 0 && Near < 2600.0)
	{
		Step(Being.Group->GetComponentLocation(), Being.Speed, true, Def.kind == "hyena" ? 0.22f : 0.34f);
	}
}

// Who does what, scene by scene. The rules move them; this is how they look while they do it.
void ARadiciMissionStage::Direct(const MissionRun& Run, size_t Index, FBeing& Being, double& Facing, float DeltaSeconds)
{
	const MissionAgent& Agent = Run.agents()[Index];
	const MissionAgentDef& Def = Run.def().agents[Agent.def];
	FRadiciAction& Act = Being.Figure->Puppet.Action;
	const std::string& Phase = Run.phase().id;
	const double H = Being.Figure->Puppet.GetHeight();
	const FVector Here = Being.Group->GetComponentLocation();
	const FVector2D Player(PlayerPlace), ToPlayer = Player - Being.Place;
	const bool bStill = Being.Speed < 22.0, bNotices = Agent.mood == AgentMood::Alert && Being.Mood == AgentMood::Calm;
	const auto LookAt = [&](const FVector& Place)
	{
		Act.Look = Being.Figure->GetComponentTransform().InverseTransformPosition(Place);
		Act.bLook = true;
	};
	const FVector PlayerFace = PlayerPlace + FVector(0.0, 0.0, Immortal.Puppet.GetHeight() * 0.9);
	const auto Speak = [&](const TCHAR* Name, float Volume, float Reach, float Least, float Most)
	{
		if ((Being.Voice -= DeltaSeconds) <= 0.0f)
		{
			Being.Voice = FMath::FRandRange(Least, Most);
			Sounds->PlayAt(Name, Here + FVector(0.0, 0.0, H * 0.9), Volume, Reach);
			return true;
		}
		return false;
	};
	if (Agent.mood == AgentMood::Alert || Agent.mood == AgentMood::Chasing)
	{
		LookAt(PlayerFace);
		Facing = bStill ? YawTo(ToPlayer) : Facing;
	}

	if (Def.kind == "hyena")
	{
		Act.Alert = Agent.mood == AgentMood::Alert || Agent.mood == AgentMood::Chasing ? 1.0f : 0.0f;
		Act.Limp = Def.id == "hyena_lame" ? 1.0f : 0.0f;
		if (bNotices)
		{
			Sounds->PlayAt(TEXT("hyena_growl"), Here, 1.0f, VoiceSound);
			Being.Voice = FMath::Max(Being.Voice, 4.0f);
		}
		else if (Phase != "silence")
		{
			Speak(FMath::RandBool() ? TEXT("hyena_whoop") : TEXT("hyena_giggle"), 0.9f, FarSound, 9.0f, 21.0f);
		}
		return;
	}
	if (Def.id == "gatherer")
	{
		if (Phase == "sighting" && Agent.mood == AgentMood::Calm)
		{
			Act.Dig = 1.0f;
			Facing = 38.0;
			Speak(TEXT("voice_band_call"), 0.35f, VoiceSound, 14.0f, 24.0f);
		}
		return;
	}
	if (Def.id == "child_tall" || Def.id == "child_small")
	{
		if (Phase == "sighting" && bStill)
		{
			// They pull at a root, fall over when it comes, and laugh.
			const float Turn = FMath::Fmod(Being.Clock, 9.5f);
			Act.Work = Turn < 6.6f ? 1.0f : 0.0f;
			Act.Sit = Turn >= 6.6f && Turn < 8.9f ? 1.0f : 0.0f;
			Facing = Def.id == "child_tall" ? -35.0 : 140.0;
			if (Turn >= 6.7f && Turn - DeltaSeconds < 6.7f)
			{
				Sounds->PlayAt(TEXT("voice_child_laugh"), Here, 0.8f, VoiceSound);
			}
		}
		return;
	}
	if (Def.id == "young_hunter")
	{
		const bool bAtStone = Agent.mood == AgentMood::Done && Agent.waitMs > 0;
		if (bAtStone && FVector2D::Distance(Being.Place, At(Agent.at)) < 60.0)
		{
			// He takes everything and looks at every bush.
			Facing = 180.0;
			Act.Crouch = 0.9f;
			const double Busy = FMath::Sin(Being.Clock * 4.0);
			Act.Hand[0] = FVector(0.33 * H + 4.0 * Busy, -12.0, 56.0);
			Act.Hand[1] = FVector(0.33 * H - 4.0 * Busy, 12.0, 56.0);
			Act.Reach[0] = Act.Reach[1] = 1.0f;
			Speak(TEXT("voice_man"), 0.9f, VoiceSound, 1.6f, 2.8f);
		}
		else if (Agent.mood == AgentMood::Done)
		{
			Being.bFled = true;
		}
		const double Glance = 55.0 * FMath::Sin(Being.Clock * 0.9);
		if (Agent.mood != AgentMood::Alert)
		{
			LookAt(Here + FRotator(0.0, Being.Yaw + Glance, 0.0).Vector() * 900.0 + FVector(0.0, 0.0, 130.0));
		}
		return;
	}
	if (Def.kind == "oru")
	{
		Act.Limp = 1.0f;
		const bool bAtStone = Def.behaviour == AgentBehaviour::Visit && Agent.mood == AgentMood::Done && Agent.waitMs > 0;
		if (bAtStone)
		{
			// She sits down before she touches anything; eats; and looks straight at the reeds.
			Facing = 180.0;
			Act.Sit = 1.0f;
			const float Turn = FMath::Fmod(Being.Clock, 3.2f);
			Act.Hand[1] = Turn < 1.5f ? FVector(0.34 * H, 8.0, 57.0) : FVector(0.11 * H, 3.0, 0.43 * H);
			Act.Reach[1] = 1.0f;
			if (Agent.waitMs < 3200)
			{
				LookAt(PlayerFace);
			}
			Speak(TEXT("voice_oru"), 0.9f, VoiceSound, 3.0f, 5.0f);
		}
		else if (Def.id == "oru_waiting" || Phase == "marsh")
		{
			Facing = YawTo(ToPlayer);
			LookAt(PlayerFace);
			if (Phase == "marsh")
			{
				// A hand flat at the height of a child. Then the reeds. Then you.
				const float Turn = FMath::Fmod(Being.Clock, 12.0f);
				const FVector Reeds = Being.Figure->GetComponentTransform().InverseTransformVectorNoScale(FVector(0.98, 0.19, 0.0));
				const FVector Shoulder = Being.Figure->Puppet.RestJoint(ERadiciBone::UpperArmL);
				Act.Hand[0] = Turn < 5.0f ? FVector(0.20 * H, -0.19 * H, 110.0) : Shoulder + (Turn < 8.0f ? Reeds : FVector(1.0, 0.1, 0.0)) * 0.34 * H;
				Act.Reach[0] = Turn < 10.0f ? 1.0f : 0.0f;
				if (Turn >= 5.0f && Turn < 8.0f)
				{
					LookAt(Here + FVector(3000.0, 600.0, 100.0));
				}
				Speak(TEXT("voice_oru"), 0.9f, VoiceSound, 5.0f, 9.0f);
			}
			else if (ToPlayer.Size() < 1500.0)
			{
				Speak(TEXT("voice_oru"), 0.9f, VoiceSound, 6.0f, 11.0f);
			}
		}
		if (Being.HandsUp > 0.0f)
		{
			Being.HandsUp -= DeltaSeconds;
			for (int32 Side = 0; Side < 2; ++Side)
			{
				Act.Hand[Side] = FVector(0.20 * H, (Side ? 0.15 : -0.15) * H, 0.70 * H);
				Act.Reach[Side] = 1.0f;
			}
		}
		return;
	}
	if (Def.id == "searcher")
	{
		const double Glance = 60.0 * FMath::Sin(Being.Clock * 0.8);
		LookAt(Here + FRotator(0.0, Being.Yaw + Glance, 0.0).Vector() * 900.0 + FVector(0.0, 0.0, 120.0));
		Speak(TEXT("voice_band_call"), 0.8f, FarSound, 9.0f, 15.0f);
		return;
	}
	if (Def.character == "C026")
	{
		const bool bSits = bStill && Phase != "home";
		Act.Sit = bSits ? 1.0f : 0.0f;
		if (Phase == "why")
		{
			Facing = YawTo(ToPlayer);
			LookAt(PlayerFace);
			if (Being.Voice < 2.0f && FMath::RandHelper(3) == 0)
			{
				Speak(TEXT("voice_hollo_sniff"), 0.7f, NearSound, 3.0f, 6.0f);
			}
			else
			{
				Speak(TEXT("voice_hollo_small"), 0.7f, NearSound, 3.0f, 6.0f);
			}
		}
		else if (Phase == "dark" && ToPlayer.Size() < 420.0)
		{
			LookAt(PlayerFace);
		}
	}
}

// Keeps what someone carries in their hands.
void ARadiciMissionStage::HoldTool(FBeing& Being)
{
	if (!Being.Held)
	{
		return;
	}
	const FRadiciPuppet& Puppet = Being.Figure->Puppet;
	FRadiciAction& Act = Being.Figure->Puppet.Action;
	const double H = Puppet.GetHeight();
	const FVector Right = Being.Figure->Palm(1), Left = Being.Figure->Palm(0);
	FVector Foot, Up;
	if (Being.Holding == EHeld::Digger)
	{
		// Both hands on it while she digs; in one hand otherwise. The stick lies along X, its point at +X.
		const bool bDigs = Act.Dig > 0.5f;
		const FVector Down = bDigs ? (Left - Right + FVector(0.0, 0.0, -14.0)).GetSafeNormal(1e-4, -FVector::UpVector) : FVector(0.95, 0.0, -0.30);
		Being.Held->SetRelativeTransform(FTransform(FRotationMatrix::MakeFromX(Down).ToQuat(), (bDigs ? (Left + Right) * 0.5 : Right) + Down * (bDigs ? 14.0 : 5.0)));
		const bool bKeeps = Being.Mood != AgentMood::Leaving && Act.Speed < 300.0f;
		Being.Held->SetVisibility(bKeeps && Being.bThere);
		return;
	}
	if (Being.Holding == EHeld::Staff && Act.Sit > 0.5f)
	{
		// Laid down beside her.
		Being.Held->SetRelativeTransform(FTransform(FRotationMatrix::MakeFromZX(FVector(1.0, 0.12, 0.03), FVector::UpVector).ToQuat(), FVector(-55.0, 34.0, 3.0)));
		return;
	}
	const bool bWalks = Being.Speed > 60.0;
	if (Being.Holding == EHeld::Spear && (bWalks || Act.Crouch > 0.5f))
	{
		if (!bWalks)
		{
			Being.Held->SetRelativeTransform(FTransform(FRotationMatrix::MakeFromZX(FVector(0.25, 0.97, 0.04), FVector::UpVector).ToQuat(), FVector(-10.0, -60.0, 3.0)));
			return;
		}
		Up = FVector(0.97, 0.02, 0.22).GetSafeNormal();
		Foot = Right - Up * 88.0;
	}
	else
	{
		// It walks along with the opposite foot.
		const FVector Lead = Puppet.Joint(ERadiciBone::FootL) - Puppet.RestJoint(ERadiciBone::FootL);
		Foot = FVector(0.145 * H + Lead.X * 0.62, 0.190 * H, FMath::Max(Lead.Z * 0.5 - 2.0, 0.0));
		Up = (Right - Foot).GetSafeNormal(1e-4, FVector::UpVector);
		Act.Hand[1] = FVector(0.165 * H + Lead.X * 0.32, 0.165 * H, 0.60 * H);
		Act.Reach[1] = Being.HandsUp > 0.0f ? Act.Reach[1] : 1.0f;
	}
	Being.Held->SetRelativeTransform(FTransform(FRotationMatrix::MakeFromZX(Up, FVector::XAxisVector).ToQuat(), Foot));
}

// Small birds on the ground: they peck, hop, and fly on together to where the script wants them.
void ARadiciMissionStage::ShowFlock(FBeing& Being, float DeltaSeconds)
{
	const FVector Middle(Being.Place, 0.0);
	bool bRises = false;
	for (int32 Index = 0; Index < Being.Birds.Num(); ++Index)
	{
		FBird& Bird = Being.Birds[Index];
		if (Bird.Way >= 1.0f)
		{
			Bird.Wait -= DeltaSeconds;
			const bool bScared = FVector::Dist2D(Bird.To, PlayerPlace) < 260.0;
			if (bScared || (Bird.Wait <= 0.0f && FVector::Dist2D(Bird.To, Middle + Bird.Spot) > 330.0))
			{
				Bird.From = Bird.To;
				Bird.To = Middle + Bird.Spot;
				if (FVector::Dist2D(Bird.To, PlayerPlace) < 420.0)
				{
					Bird.To += (Bird.To - PlayerPlace).GetSafeNormal2D(1e-4, FVector::XAxisVector) * 560.0;
				}
				Bird.To.Z = Land.HeightAt(Bird.To.X, Bird.To.Y);
				Bird.Way = 0.0f;
				Bird.Wait = FMath::FRandRange(0.1f, 1.6f);
				bRises |= bScared;
			}
		}
		else
		{
			Bird.Way = FMath::Min(Bird.Way + DeltaSeconds * 420.0f / static_cast<float>(FMath::Max(FVector::Dist2D(Bird.From, Bird.To), 300.0)), 1.0f);
		}
		const bool bFlies = Bird.Way < 1.0f;
		const double Along = Soft(0.0, 1.0, Bird.Way);
		FVector Place = FMath::Lerp(Bird.From, Bird.To, Along);
		double Pitch = 0.0;
		const double Beat = Being.Clock + Index * 0.37;
		if (bFlies)
		{
			Place.Z += FMath::Sin(UE_DOUBLE_PI * Along) * FMath::Min(FVector::Dist2D(Bird.From, Bird.To) * 0.28, 330.0);
			Pitch = 24.0 * FMath::Cos(UE_DOUBLE_PI * Along);
		}
		else
		{
			Place.Z = Land.HeightAt(Place.X, Place.Y);
			Pitch = FMath::Fmod(Beat, 2.3) < 0.9 ? -46.0 * FMath::Abs(FMath::Sin(Beat * 9.0)) : 0.0;
		}
		const double Yaw = bFlies || Bird.From != Bird.To ? (Bird.To - Bird.From).Rotation().Yaw : Index * 51.0;
		Bird.Body->SetWorldLocationAndRotation(Place, FRotator(Pitch, Yaw + (bFlies ? 0.0 : 35.0 * FMath::Sin(Beat * 0.4)), 0.0));
		for (int32 Side = 0; Side < 2; ++Side)
		{
			// Spread and beating in the air, folded along the back on the ground.
			const double Flap = bFlies ? 52.0 * FMath::Sin(Beat * 34.0) : 0.0;
			const FRotator Turn = bFlies ? FRotator(0.0, 0.0, Side ? -Flap : Flap) : FRotator(-4.0, Side ? 78.0 : -78.0, Side ? -12.0 : 12.0);
			Bird.Wings[Side]->SetRelativeRotation(Turn);
		}
	}
	if (bRises)
	{
		Sounds->PlayAt(TEXT("birds_take_off"), FVector(Being.Place, 120.0), 0.9f, VoiceSound);
	}
	if ((Being.Voice -= DeltaSeconds) <= 0.0f)
	{
		Being.Voice = FMath::FRandRange(1.2f, 3.4f);
		Sounds->PlayAt(TEXT("bird_feed"), FVector(Being.Place, 60.0), 0.7f, VoiceSound);
	}
}

// ---------------------------------------------------------------------------
// The player and the camera
// ---------------------------------------------------------------------------
FVector2D ARadiciMissionStage::Walk(const FVector2D& From, const FVector2D& To)
{
	FHitResult Hit;
	const auto IsFree = [&](const FVector2D& Goal)
	{
		const auto Waist = [this](const FVector2D& Place) { return FVector(Place, Land.HeightAt(Place.X, Place.Y) + 85.0); };
		return !GetWorld()->SweepSingleByChannel(Hit, Waist(From), Waist(Goal), FQuat::Identity, ECC_Pawn, FCollisionShape::MakeSphere(32.0f)) || Hit.bStartPenetrating;
	};
	if (IsFree(To))
	{
		return To;  // or already inside something: then the way out is open
	}
	// Stones never stop the player dead: the way bends around them, and stays on one side until it is clear.
	const FVector2D Way = To - From, Wall = FVector2D(Hit.ImpactNormal).GetSafeNormal();
	const double Now = GetWorld()->GetTimeSeconds();
	if (Now > PassUntil)
	{
		PassSide = FVector2D::CrossProduct(Way, Wall) < 0.0 ? -1.0 : 1.0;
	}
	for (double Turn = 15.0; Turn < 95.0; Turn += 15.0)
	{
		const FVector2D Goal = From + Way.GetRotated(Turn * PassSide) * FMath::Lerp(1.0, 0.6, Turn / 90.0) + Wall * 0.1;
		if (IsFree(Goal))
		{
			PassUntil = Now + 0.4;
			return Goal;
		}
	}
	return From;
}

void ARadiciMissionStage::SetPlayer(const FVector2D& Place, float Yaw, bool bCrouch, float Speed, float DeltaSeconds)
{
	const bool bJump = bJustBuilt || FVector2D::Distance(FVector2D(PlayerPlace), Place) > 1500.0;
	bJustBuilt = false;
	PlayerPlace = FVector(Place, Land.FootingAt(Place.X, Place.Y));
	// Busy hands: the body turns to what it is doing.
	const FVector2D ToWork = DoingAt - Place;
	const double Facing = bDoing && Speed < 1.0f && ToWork.Size() > 25.0 ? YawTo(ToWork) : Yaw;
	PlayerYaw = bJump ? Facing : FMath::FInterpTo(PlayerYaw, PlayerYaw + FRotator::NormalizeAxis(Facing - PlayerYaw), static_cast<double>(DeltaSeconds), 11.0);
	Crouched = FMath::FInterpTo(Crouched, bCrouch ? 1.0 : 0.0, static_cast<double>(DeltaSeconds), 8.0);

	FRadiciPuppet& Puppet = Immortal.Puppet;
	FRadiciAction Act = Speed < 1.0f ? Doing : FRadiciAction();
	Act.Speed = Speed;
	Act.Crouch = FMath::Max(Act.Crouch, bCrouch ? 1.0f : 0.0f);
	for (const FBeing& Being : Beings)
	{
		// A small hand in yours.
		if (Being.bThere && Being.Figure && FVector2D::Distance(Being.Place, Place) < 75.0 && Being.Figure->Puppet.Action.Reach[1] > 0.5f && Being.Holding == EHeld::Nothing)
		{
			Act.Hand[0] = FVector(0.03, -0.155, 0.47) * Puppet.GetHeight();
			Act.Reach[0] = 0.85f;
			Act.Look = PlayerRoot->GetComponentTransform().InverseTransformPosition(FVector(Being.Place, PlayerPlace.Z + 60.0));
			Act.bLook = Speed < 1.0f;
		}
	}
	Puppet.Action = Act;
	if (bJump)
	{
		Puppet.Snap();
	}
	Puppet.Update(DeltaSeconds);
	PlayerRoot->SetWorldLocationAndRotation(PlayerPlace, FRotator(0.0, PlayerYaw, 0.0));
	PlayerBody->SetVisibility(true, true);
	Immortal.Show(*PlayerBody, *PlayerHead);
	if (Puppet.Footfalls() > 0)
	{
		Step(PlayerPlace, Speed, bCrouch, bCrouch ? 0.30f : Speed > 400.0f ? 0.85f : 0.55f);
	}
}

void ARadiciMissionStage::FollowPlayer(float ViewYaw, float ViewPitch, float DeltaSeconds)
{
	const double Low = FMath::Max(Crouched * 0.24, FMath::Max(Immortal.Puppet.Action.Work, Immortal.Puppet.Action.Dig) * 0.20);
	const FVector Pivot = PlayerPlace + FVector(0.0, 0.0, Immortal.Puppet.GetHeight() * (0.93 - Low));
	const auto Behind = [&](double Lift)
	{
		const FRotator Way(ViewPitch - Lift, ViewYaw, 0.0);
		return Pivot - Way.Vector() * CameraDistance + FRotationMatrix(Way).GetScaledAxis(EAxis::Y) * 45.0;
	};
	const auto Room = [&](double Lift)
	{
		FHitResult Hit;
		const bool bHit = GetWorld()->SweepSingleByChannel(Hit, Pivot, Behind(Lift), FQuat::Identity, ECC_Camera, FCollisionShape::MakeSphere(16.0f)) && !Hit.bStartPenetrating;
		return bHit ? FMath::Max(Hit.Time * CameraDistance, 45.0) : CameraDistance;
	};
	// With a rock right behind, it looks over the player from higher up instead of from the neck.
	double Lift = 0.0, Most = Room(0.0);
	for (double Try = 20.0; Try < 61.0 && Most < 0.6 * CameraDistance && ViewPitch - Try > -80.0; Try += 20.0)
	{
		const double Found = Room(Try);
		if (Found > Most + 25.0)
		{
			Most = Found;
			Lift = Try;
		}
	}
	CameraLift = FMath::FInterpTo(CameraLift, Lift, static_cast<double>(DeltaSeconds), 5.0);
	const FVector Wanted = Behind(CameraLift);
	const FRotator View(ViewPitch - CameraLift * 0.8, ViewYaw, 0.0);
	const double Away = CameraLift < 1.0 && Lift < 1.0 ? Most : Room(CameraLift);
	// In at once, out slowly.
	CameraAway = Away < CameraAway ? Away : FMath::FInterpTo(CameraAway, Away, static_cast<double>(DeltaSeconds), 3.0);
	FVector Location = FMath::Lerp(Pivot, Wanted, CameraAway / CameraDistance);
	Location.Z = FMath::Max(Location.Z, FMath::Max(Land.HeightAt(Location.X, Location.Y), FRadiciLand::WaterLevel) + 30.0);
	Camera->SetWorldLocationAndRotation(Location, View);
	PlayerBody->SetVisibility(CameraAway > 75.0, true);
	Surround();
}

void ARadiciMissionStage::SetFilmView(const FVector& From, const FVector& Aim)
{
	const FVector Lift(0.0, 0.0, Land.HeightAt(0.0, 0.0));
	FVector Eye = From + Lift;
	Eye.Z = FMath::Max(Eye.Z, Land.HeightAt(Eye.X, Eye.Y) + 22.0);
	Camera->SetWorldLocationAndRotation(Eye, (Aim + Lift - Eye).Rotation());
	Surround();
}

// What goes along with the camera: the sky, the grass, and the reeds that bend out of its way.
void ARadiciMissionStage::Surround()
{
	const FVector Eye = Camera->GetComponentLocation();
	Dome->SetWorldLocation(Eye);
	Meadow->Follow(Eye);
	if (World)
	{
		const double Waist = Immortal.Puppet.GetHeight() * 0.6;
		UKismetMaterialLibrary::SetVectorParameterValue(this, World, TEXT("Player"), FLinearColor(static_cast<float>(PlayerPlace.X), static_cast<float>(PlayerPlace.Y), static_cast<float>(PlayerPlace.Z + Waist), 1.0f));
		UKismetMaterialLibrary::SetVectorParameterValue(this, World, TEXT("Eye"), FLinearColor(static_cast<float>(Eye.X), static_cast<float>(Eye.Y), static_cast<float>(Eye.Z), 1.0f));
	}
}

void ARadiciMissionStage::SetWorld(const TCHAR* Name, float Value)
{
	float& Now = WorldNow.FindOrAdd(Name, -1.0f);
	if (World && FMath::Abs(Now - Value) > 0.002f)
	{
		UKismetMaterialLibrary::SetScalarParameterValue(this, World, Name, Value);
		Now = Value;
	}
}

// The sun is up from 6 to 19: it rises in the east (+Y), stands in the south (-X) at noon. Autumn, so never high.
void ARadiciMissionStage::SetHour(float Hour)
{
	const double Clock = FMath::Fmod(Hour, 24.0f);
	const double Day = (Clock - 6.0) / 13.0;
	const double Below = Clock < 6.0 ? 6.0 - Clock : Clock - 19.0;
	const double High = Day >= 0.0 && Day <= 1.0 ? 43.0 * FMath::Sin(UE_DOUBLE_PI * Day) : -FMath::Min(Below * 10.0, 30.0);
	const double Turn = UE_DOUBLE_PI * FMath::Clamp(Day, -0.1, 1.1);
	const FVector ToSun = (FVector(-FMath::Sin(Turn), FMath::Cos(Turn), 0.0) * FMath::Cos(FMath::DegreesToRadians(High)) + FVector(0.0, 0.0, FMath::Sin(FMath::DegreesToRadians(High)))).GetSafeNormal();
	const double Night = 1.0 - Soft(-10.0, -1.0, High);
	const double Light = Soft(-4.0, 3.0, High);
	// The moon is full: it goes down in the west only when the sun is really up, so there is always something to see by.
	const double Moonlight = 1.0 - Soft(0.0, 6.0, High);
	// On the horizon the sun colors everything it touches: a little less of it on things, and as much as ever in the sky.
	const double Golden = Soft(-3.0, 0.5, High) * (1.0 - Soft(4.0, 12.0, High));
	const double Softer = FMath::RoundToDouble(50.0 * (1.0 - 0.44 * Golden)) / 50.0;

	// What the eye and the sky do at each height of the sun, in degrees: chosen on pictures of every hour.
	struct FLook
	{
		double High, Exposure, Sky;
	};
	static const FLook Looks[] = {{-30.0, -2.4, 5.5}, {-3.0, -2.2, 5.5}, {0.0, -1.7, 5.5}, {3.5, -1.1, 5.5}, {7.0, -0.7, 4.5}, {13.0, -0.3, 4.0}, {20.0, 0.1, 3.5}, {43.0, 0.5, 3.0}};
	int32 Next = 1;
	while (Next + 1 < UE_ARRAY_COUNT(Looks) && Looks[Next].High < High)
	{
		++Next;
	}
	const FLook &From = Looks[Next - 1], &To = Looks[Next];
	const double Part = FMath::Clamp((High - From.High) / (To.High - From.High), 0.0, 1.0);

	Sun->SetWorldRotation((-ToSun).Rotation());
	Sun->SetIntensity(static_cast<float>(7.0 * Soft(-16.0, -4.0, High) * Softer));
	Atmosphere->SetSkyLuminanceFactor(FLinearColor::White * static_cast<float>(1.0 / Softer));
	Sun->SetCastShadows(High > 0.4);
	Moon->SetIntensity(static_cast<float>(0.55 * Moonlight));
	Moon->SetVisibility(Moonlight > 0.01);
	Moon->SetCastShadows(Moonlight > 0.4);
	Sky->SetIntensity(static_cast<float>(FMath::Lerp(From.Sky, To.Sky, Part)));
	const float Exposure = static_cast<float>(FMath::Lerp(From.Exposure, To.Exposure, Part));
	Camera->PostProcessSettings.AutoExposureMinBrightness = Exposure;
	Camera->PostProcessSettings.AutoExposureMaxBrightness = Exposure;
	const double Color = FMath::Lerp(1.0, 0.72, Night) * (1.0 - 0.17 * Golden);
	Camera->PostProcessSettings.ColorSaturation = FVector4(Color, Color, FMath::Lerp(1.0, 0.86, Night), 1.0);
	Fog->SetFogDensity(static_cast<float>(FMath::Lerp(0.0028, 0.0075, 1.0 - Soft(4.0, 22.0, High))));

	SetWorld(TEXT("Night"), static_cast<float>(Night));
	SetWorld(TEXT("Frost"), static_cast<float>(Soft(2.5, 5.0, Clock) * (1.0 - Soft(6.7, 8.6, Clock))));
	if (DomeLook)
	{
		const double Glow = Soft(-9.0, 1.0, High) * (1.0 - Soft(6.0, 30.0, High));
		const FLinearColor Lit = FMath::Lerp(FLinearColor(0.010f, 0.014f, 0.024f), FMath::Lerp(FLinearColor(0.42f, 0.30f, 0.27f), FLinearColor(1.35f, 1.38f, 1.42f), static_cast<float>(Soft(0.0, 18.0, High))), static_cast<float>(Soft(-10.0, 2.0, High)));
		DomeLook->SetScalarParameterValue(TEXT("Stars"), static_cast<float>(0.55 * Night));
		DomeLook->SetVectorParameterValue(TEXT("CloudColor"), Lit);
		DomeLook->SetVectorParameterValue(TEXT("SunColor"), FLinearColor(3.2f, 1.35f, 0.55f) * static_cast<float>(Glow) + FLinearColor(0.9f, 0.85f, 0.75f) * static_cast<float>(Light * 0.6));
		DomeLook->SetVectorParameterValue(TEXT("SunWay"), FLinearColor(static_cast<float>(ToSun.X), static_cast<float>(ToSun.Y), static_cast<float>(ToSun.Z), 0.0f));
	}
}

// ---------------------------------------------------------------------------
// The film
// ---------------------------------------------------------------------------
void ARadiciMissionStage::ShowShot(const FilmShot& Shot, float Along, float DeltaSeconds)
{
	const auto Point = [Along](const int32_t (&A)[3], const int32_t (&B)[3])
	{
		return FMath::Lerp(FVector(A[0], A[1], A[2]), FVector(B[0], B[1], B[2]), static_cast<double>(Along));
	};
	const bool bFirst = ShotHeard != ToString(Shot.id);
	const bool bBody = !Shot.body.empty();
	PlayerPlace = FVector(0.0, 0.0, Land.HeightAt(0.0, 0.0));
	PlayerYaw = 0.0;
	FRadiciAction& Act = Immortal.Puppet.Action;
	Act = FRadiciAction();
	Act.Lie = 1.0f;
	Act.Rise = Shot.body == "rising" ? Along : Shot.body == "standing" ? 1.0f : 0.0f;
	if (Shot.id == "hands")
	{
		// Turning the hands over in front of the eyes: first the backs, then the palms.
		const double H = Immortal.Puppet.GetHeight();
		const double Over = UE_DOUBLE_PI * (1.0 - Soft(0.40, 0.62, Along)) + 0.16 * FMath::Sin(Along * 30.0);
		Act.Fingers = FVector(0.42, 0.10, 0.90).GetSafeNormal();
		Act.Palm = FQuat(Act.Fingers, Over).RotateVector(FVector(-0.90, 0.0, 0.42));
		const double Up = Soft(0.10, 0.34, Along) * (1.0 - Soft(0.86, 1.0, Along));
		for (int32 Side = 0; Side < 2; ++Side)
		{
			const double Out = Side ? 1.0 : -1.0;
			Act.Hand[Side] = FVector(-0.645 * H + 2.5 * FMath::Sin(Along * 21.0 + Side * 1.8), Out * (0.078 * H + 1.5 * FMath::Sin(Along * 17.0)), 0.325 * H);
			Act.Reach[Side] = static_cast<float>(Up);
		}
	}
	if (bFirst)
	{
		Immortal.Puppet.Snap();
	}
	Immortal.Puppet.Update(DeltaSeconds);
	PlayerRoot->SetWorldLocationAndRotation(PlayerPlace, FRotator::ZeroRotator);
	PlayerBody->SetVisibility(bBody, true);
	if (bBody)
	{
		Immortal.Show(*PlayerBody, *PlayerHead);
	}
	// It ends where the first mission begins: light in the east, and no sun yet.
	SetHour(Shot.look == "sunrise" ? 5.3f + 0.35f * Along : 4.9f);
	SetFilmView(Point(Shot.from, Shot.to), Point(Shot.aimFrom, Shot.aimTo));

	if (!bFirst)
	{
		return;
	}
	ShotHeard = ToString(Shot.id);
	Sounds->Bed(TEXT("amb_wind_day"), Shot.id == "dark" ? 0.16f : Shot.id == "plain" ? 0.75f : 0.38f, 4.0f);
	Sounds->Bed(TEXT("amb_heart"), Shot.id == "dark" || Shot.id == "eyes" ? 0.55f : 0.0f, 5.0f);
	Sounds->Bed(TEXT("amb_reeds"), Shot.id == "grass" ? 0.6f : Shot.id == "eyes" || Shot.id == "hands" ? 0.25f : 0.0f, 2.5f);
	Sounds->Bed(TEXT("amb_water"), Shot.id == "stone" ? 0.14f : 0.0f, 5.0f);
	Sounds->Bed(TEXT("amb_birds"), Shot.id == "plain" ? 0.10f : Shot.id == "stone" ? 0.18f : 0.0f, 8.0f);
	if (Shot.id == "dark")
	{
		Sounds->Play(TEXT("breath_slow"), 0.9f);
	}
	else if (Shot.id == "eyes")
	{
		Sounds->Bed(TEXT("mus_waking"), 0.75f, 0.5f);  // as a bed, so that it goes away with the film
	}
	else if (Shot.id == "hands")
	{
		Sounds->Play(TEXT("hand_soil"), 0.9f);
	}
	else if (Shot.id == "rise")
	{
		Sounds->Play(TEXT("breath_effort"), 0.85f);
		Sounds->Play(TEXT("body_rustle"), 0.7f);
	}
	else if (Shot.id == "plain")
	{
		Sounds->Play(TEXT("gust"), 0.6f);
	}
}

// ---------------------------------------------------------------------------
// Sounds
// ---------------------------------------------------------------------------
void ARadiciMissionStage::PlaySound(const FString& Name, float Volume)
{
	Sounds->Play(Name, Volume);
}

void ARadiciMissionStage::Hush(float Seconds)
{
	Sounds->Hush(Seconds);
}

void ARadiciMissionStage::Pause(bool bPause)
{
	Sounds->Pause(bPause);
}

void ARadiciMissionStage::Step(const FVector& Place, double Speed, bool bSoft, float Volume)
{
	static const TCHAR* const Names[] = {TEXT("step_grass"), TEXT("step_earth"), TEXT("step_mud"), TEXT("step_water")};
	const ERadiciGround Ground = Land.GroundAt(Place.X, Place.Y);
	Sounds->PlayAt(Names[static_cast<int32>(Ground)], Place, Volume, NearSound, FMath::FRandRange(0.92f, 1.08f) * (bSoft ? 0.97f : 1.0f));
}

// The beds that are always there: wind, water, birds or crickets, and fear.
void ARadiciMissionStage::Listen(const MissionRun& Run, float Hour)
{
	const double Clock = FMath::Fmod(Hour, 24.0f);
	const double Day = Soft(4.8, 6.8, Clock) * (1.0 - Soft(18.0, 20.0, Clock));
	const std::string& Phase = Run.phase().id;
	const bool bSilence = Phase == "silence";  // whatever scared the hyenas, everything hears it
	const float Gust = Phase == "wind" ? 1.5f : 1.0f;
	Sounds->Bed(TEXT("amb_wind_day"), static_cast<float>(0.42 * Day) * Gust, 3.0f);
	Sounds->Bed(TEXT("amb_wind_night"), bSilence ? 0.10f : static_cast<float>(0.50 * (1.0 - Day)) * Gust, bSilence ? 0.8f : 3.0f);
	Sounds->Bed(TEXT("amb_birds"), static_cast<float>(0.40 * Day * (0.45 + 0.55 * (1.0 - Soft(8.0, 11.0, Clock)))), 4.0f);
	Sounds->Bed(TEXT("amb_crickets"), bSilence ? 0.0f : static_cast<float>(0.30 * (1.0 - Day) * (1.0 - 0.7 * Soft(1.0, 5.0, Clock) * (1.0 - Soft(12.0, 13.0, Clock)))), bSilence ? 0.4f : 4.0f);

	// The nearest water, wherever the player walks.
	if (Land.IsWet())
	{
		FVector2D Edge(PlayerPlace);
		for (int32 Try = 0; Try < 6; ++Try)
		{
			const double Away = Land.WaterAway(Edge.X, Edge.Y);
			const FVector2D Slope(Land.WaterAway(Edge.X + 30.0, Edge.Y) - Away, Land.WaterAway(Edge.X, Edge.Y + 30.0) - Away);
			Edge -= Slope.GetSafeNormal() * FMath::Max(Away, 0.0) * 0.85;
		}
		const bool bFound = Land.WaterAway(Edge.X, Edge.Y) < 600.0;
		Sounds->Source(TEXT("water"), TEXT("amb_water"), FVector(Edge, 0.0), bFound ? 0.9f : 0.0f, 7500.0f);
	}
	double Nearest = 1.0e9;
	FVector Reeds = PlayerPlace;
	bool bHollo = false;
	for (size_t Index = 0; Index < Run.entities().size(); ++Index)
	{
		const MissionEntity& Entity = Run.entities()[Index];
		const MissionEntityDef& Def = Run.def().entities[Entity.def];
		const double Away = FVector2D::Distance(At(Entity.at), FVector2D(PlayerPlace));
		if ((Def.kind == "reeds" || Def.kind == "reeds_edge") && Away < Nearest)
		{
			Nearest = Away;
			Reeds = FVector(At(Entity.at), PlayerPlace.Z + 120.0);
		}
		if (Def.kind == "camp")
		{
			Sounds->Source(TEXT("camp"), TEXT("amb_band"), FVector(At(Entity.at), 120.0), 0.9f, 11000.0f);
		}
	}
	if (Nearest < 1.0e8)
	{
		Sounds->Source(TEXT("reeds"), TEXT("amb_reeds"), Reeds, 0.9f, 3600.0f);
	}

	// The boy hums to keep himself company, and stops when he hears you.
	bool bHunted = false, bWatched = false;
	for (size_t Index = 0; Index < Run.agents().size(); ++Index)
	{
		const MissionAgent& Agent = Run.agents()[Index];
		const MissionAgentDef& Def = Run.def().agents[Agent.def];
		if (!Run.agentPresent(Index))
		{
			continue;
		}
		if (Def.character == "C026")
		{
			bHollo = true;
			const double Away = FVector2D::Distance(At(Agent.at), FVector2D(PlayerPlace));
			const bool bHears = Phase != "dark" || Away < 350.0 || (Away < 1300.0 && Crouched < 0.5 && Immortal.Puppet.Action.Speed > 20.0f);
			Sounds->Source(TEXT("hollo"), TEXT("voice_hollo_hum"), FVector(At(Agent.at), 90.0), bHears ? 0.0f : 1.0f, 5200.0f, bHears ? 0.25f : 2.0f);
		}
		if (Def.onSeen == AgentReaction::Attack)
		{
			bHunted |= Agent.mood == AgentMood::Chasing;
			bWatched |= Agent.mood == AgentMood::Alert;
		}
	}
	if (!bHollo)
	{
		Sounds->Source(TEXT("hollo"), TEXT("voice_hollo_hum"), PlayerPlace, 0.0f, 5200.0f);
	}
	const double Warmth = Run.def().warmth.on ? Run.warmth().raw / 65536.0 : 1.0;
	Sounds->Bed(TEXT("mus_hunted"), bHunted ? 0.75f : bWatched ? 0.40f : 0.0f, bHunted ? 0.6f : 2.5f);
	Sounds->Bed(TEXT("amb_shiver"), static_cast<float>(0.7 * FMath::Clamp((0.5 - Warmth) / 0.4, 0.0, 1.0)), 2.0f);
	Sounds->Bed(TEXT("amb_heart"), bHunted ? 0.7f : static_cast<float>(0.6 * FMath::Clamp((0.25 - Warmth) / 0.2, 0.0, 1.0)), 1.5f);
	if (Run.def().warmth.on && Warmth < 0.6)
	{
		Immortal.Puppet.Action.Cold = static_cast<float>(FMath::Clamp((0.6 - Warmth) / 0.3, 0.0, 1.0));
	}
}

void ARadiciMissionStage::Hear(const MissionRun& Run, const MissionEvent& Event)
{
	const auto From = [&](const std::string& Who) -> FVector
	{
		for (size_t Index = 0; Index < Run.agents().size(); ++Index)
		{
			if (Run.def().agents[Run.agents()[Index].def].id == Who)
			{
				return FVector(At(Run.agents()[Index].at), 110.0);
			}
		}
		return PlayerPlace;
	};
	switch (Event.kind)
	{
	case MissionEventKind::PhaseOpened:
		if (Event.key == "silence")
		{
			Sounds->Play(TEXT("watcher"), 0.85f);
			Sounds->PlayAt(TEXT("hyena_yelp"), From("hyena_old"), 1.0f, FarSound);
			Sounds->PlayAt(TEXT("hyena_yelp"), From("hyena_lame"), 1.0f, FarSound, 1.1f);
		}
		else if (Event.key == "eyes")
		{
			Sounds->PlayAt(TEXT("hyena_giggle"), From("hyena_old"), 1.0f, FarSound);
			Sounds->PlayAt(TEXT("hyena_whoop"), From("hyena_lame"), 0.9f, FarSound);
		}
		else if (Event.key == "wind")
		{
			Sounds->Play(TEXT("gust"), 0.8f);
			Sounds->Play(TEXT("build_wall"), 0.7f);
		}
		else if (Event.key == "run")
		{
			Sounds->PlayAt(TEXT("voice_woman_bark"), From("gatherer"), 1.0f, FarSound);
		}
		break;
	case MissionEventKind::ObjectiveDone:
		Sounds->Play(TEXT("ui_goal"), 0.42f);
		break;
	case MissionEventKind::Checkpoint:
		Sounds->Play(TEXT("ui_checkpoint"), 0.40f);
		break;
	case MissionEventKind::Seen:
		if (Event.key == "gatherer")
		{
			Sounds->PlayAt(TEXT("voice_woman_bark"), From(Event.key), 1.0f, FarSound);
		}
		else if (Event.key == "young_hunter")
		{
			Sounds->PlayAt(TEXT("voice_man"), From(Event.key), 1.0f, VoiceSound);
		}
		else if (Event.key == "hollo")
		{
			Sounds->PlayAt(TEXT("body_rustle"), From(Event.key), 1.0f, VoiceSound);
		}
		break;
	case MissionEventKind::Setback:
		Sounds->Play(Event.key == "cold" ? TEXT("breath_slow") : TEXT("hyena_bite"), Event.key == "cold" ? 0.9f : 0.7f);
		Sounds->Play(TEXT("ui_setback"), 0.6f);
		break;
	case MissionEventKind::Say:
		if (Event.key == "s_hands")
		{
			for (FBeing& Being : Beings)
			{
				Being.HandsUp = Being.bThere && Being.Holding == EHeld::Staff ? 5.0f : 0.0f;
			}
		}
		break;
	case MissionEventKind::Finished:
		Hush(3.0f);
		Sounds->Play(TEXT("mus_done"), 0.8f);
		break;
	default:
		break;
	}
}
