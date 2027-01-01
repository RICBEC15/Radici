#include "RadiciMissionStage.h"

#include "Radici.h"
#include "RadiciBodyMesh.h"
#include "RadiciCharacterEditorState.h"

#include "Camera/CameraComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "ProceduralMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

using namespace radici::sim;

namespace
{
	// A hill is the top of a large flattened ball: gentle enough to walk over.
	constexpr double HillRadius = 3000.0, HillHeight = 800.0, HillSunk = 300.0;

	const FLinearColor GrassColor(0.23f, 0.22f, 0.09f);
	const FLinearColor GroundColor(0.13f, 0.12f, 0.06f);
	const FLinearColor StoneColor(0.27f, 0.27f, 0.26f);
	const FLinearColor MudColor(0.10f, 0.08f, 0.06f);
	const FLinearColor WoodColor(0.20f, 0.13f, 0.07f);
	const FLinearColor StrawColor(0.50f, 0.42f, 0.20f);
	const FLinearColor ReedColor(0.30f, 0.33f, 0.13f);
	const FLinearColor HideColor(0.28f, 0.17f, 0.09f);
	const FLinearColor SkinColor(0.45f, 0.28f, 0.19f);
	const FLinearColor MarkColor(1.0f, 0.62f, 0.15f);

	FString ToString(const std::string& Utf8)
	{
		return FString(UTF8_TO_TCHAR(Utf8.c_str()));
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

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SceneRoot);
	Camera->SetFieldOfView(75.0f);
	// A fixed exposure: night must look like night, not like a grey afternoon.
	Camera->PostProcessSettings.bOverride_AutoExposureMinBrightness = true;
	Camera->PostProcessSettings.bOverride_AutoExposureMaxBrightness = true;
	Camera->PostProcessSettings.AutoExposureMinBrightness = 1.0f;
	Camera->PostProcessSettings.AutoExposureMaxBrightness = 1.0f;
	Camera->PostProcessSettings.bOverride_MotionBlurAmount = true;
	Camera->PostProcessSettings.MotionBlurAmount = 0.0f;

	Sun = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("Sun"));
	Sun->SetupAttachment(SceneRoot);
	Sun->SetMobility(EComponentMobility::Movable);
	Sun->SetAtmosphereSunLight(true);
	Atmosphere = CreateDefaultSubobject<USkyAtmosphereComponent>(TEXT("Atmosphere"));
	Atmosphere->SetupAttachment(SceneRoot);
	Sky = CreateDefaultSubobject<USkyLightComponent>(TEXT("Sky"));
	Sky->SetupAttachment(SceneRoot);
	Sky->SetMobility(EComponentMobility::Movable);
	Sky->bRealTimeCapture = true;
	Fog = CreateDefaultSubobject<UExponentialHeightFogComponent>(TEXT("Fog"));
	Fog->SetupAttachment(SceneRoot);
	Fog->SetFogDensity(0.008f);

	static ConstructorHelpers::FObjectFinder<UMaterialInterface> Material(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Cone(TEXT("/Engine/BasicShapes/Cone.Cone"));
	BaseMaterial = Material.Object;
	CubeMesh = Cube.Object;
	SphereMesh = Sphere.Object;
	CylinderMesh = Cylinder.Object;
	ConeMesh = Cone.Object;
}

UStaticMesh* ARadiciMissionStage::MeshOf(EShape Shape) const
{
	switch (Shape)
	{
	case EShape::Sphere: return SphereMesh;
	case EShape::Cylinder: return CylinderMesh;
	case EShape::Cone: return ConeMesh;
	default: return CubeMesh;
	}
}

UMaterialInstanceDynamic* ARadiciMissionStage::Tint(const FLinearColor& Color)
{
	TObjectPtr<UMaterialInstanceDynamic>& Instance = Tints.FindOrAdd(Color.ToFColor(false));
	if (!Instance)
	{
		Instance = UMaterialInstanceDynamic::Create(BaseMaterial, this);
		Instance->SetVectorParameterValue(TEXT("Color"), Color);
	}
	return Instance;
}

void ARadiciMissionStage::Keep(USceneComponent* Component)
{
	Component->RegisterComponent();
	Made.Add(Component);
}

USceneComponent* ARadiciMissionStage::MakeGroup(const FVector& Location, float Yaw)
{
	USceneComponent* Group = NewObject<USceneComponent>(this);
	Group->SetupAttachment(SceneRoot);
	Group->SetRelativeLocationAndRotation(Location, FRotator(0.0, Yaw, 0.0));
	Keep(Group);
	return Group;
}

// The engine's basic shapes are 100 cm across with their origin in the middle.
void ARadiciMissionStage::AddPart(USceneComponent* Group, EShape Shape, const FVector& Location, const FVector& SizeCm, const FLinearColor& Color, const FRotator& Rotation)
{
	UStaticMeshComponent* Part = NewObject<UStaticMeshComponent>(this);
	Part->SetupAttachment(Group);
	Part->SetStaticMesh(MeshOf(Shape));
	Part->SetMaterial(0, Tint(Color));
	Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Part->SetRelativeLocationAndRotation(Location, Rotation);
	Part->SetRelativeScale3D(SizeCm / 100.0);
	Keep(Part);
}

UHierarchicalInstancedStaticMeshComponent* ARadiciMissionStage::MakeField(EShape Shape, const FLinearColor& Color, float CullDistance)
{
	UHierarchicalInstancedStaticMeshComponent* Field = NewObject<UHierarchicalInstancedStaticMeshComponent>(this);
	Field->SetupAttachment(SceneRoot);
	Field->SetStaticMesh(MeshOf(Shape));
	Field->SetMaterial(0, Tint(Color));
	Field->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Field->SetCastShadow(false);
	Field->SetCullDistances(static_cast<int32>(CullDistance * 0.7f), static_cast<int32>(CullDistance));
	Keep(Field);
	return Field;
}

double ARadiciMissionStage::HeightAt(double X, double Y) const
{
	double Height = 0.0;
	for (const FVector2D& Hill : Hills)
	{
		const double Part = 1.0 - FVector2D::DistSquared(Hill, FVector2D(X, Y)) / (HillRadius * HillRadius);
		if (Part > 0.0)
		{
			Height = FMath::Max(Height, HillHeight * FMath::Sqrt(Part) - HillSunk);
		}
	}
	return Height;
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
	EntityGroups.Reset();
	EntityMarkers.Reset();
	AgentGroups.Reset();
	Hills.Reset();
	if (PlayerBody->GetNumSections() == 0)
	{
		BuildPlayer();
	}

	const MissionDef& Def = Run.def();
	for (const MissionEntity& Entity : Run.entities())
	{
		if (Def.entities[Entity.def].kind == "hill")
		{
			Hills.Add(FVector2D(Entity.at.x, Entity.at.y));
		}
	}

	const double Half = Def.halfSize;
	USceneComponent* Ground = MakeGroup(FVector::ZeroVector, 0.0f);
	AddPart(Ground, EShape::Cube, FVector(0.0, 0.0, -50.0), FVector(Half * 12.0, Half * 12.0, 100.0), GroundColor);
	for (const FVector2D& Hill : Hills)
	{
		AddPart(Ground, EShape::Sphere, FVector(Hill, -HillSunk), FVector(HillRadius * 2.0, HillRadius * 2.0, HillHeight * 2.0), GroundColor);
	}

	FRandomStream Random(static_cast<int32>(contentId(Def.id)));
	UHierarchicalInstancedStaticMeshComponent* Grass = MakeField(EShape::Cone, GrassColor, 12000.0f);
	TArray<FTransform> Blades;
	const int32 Tufts = FMath::Clamp(static_cast<int32>(Half * Half * 4.0 / 60000.0), 4000, 24000);
	for (int32 Index = 0; Index < Tufts; ++Index)
	{
		const double X = Random.FRandRange(-Half, Half), Y = Random.FRandRange(-Half, Half);
		bool bBare = false;
		for (const MissionEntity& Entity : Run.entities())
		{
			const std::string& Kind = Def.entities[Entity.def].kind;
			const double Clear = Def.entities[Entity.def].radius + 120.0;
			bBare |= (Kind == "water" || Kind == "mud" || Kind == "hollow_dry" || Kind == "flat_stone") && FVector2D::DistSquared(FVector2D(X, Y), FVector2D(Entity.at.x, Entity.at.y)) < Clear * Clear;
		}
		if (bBare)
		{
			continue;
		}
		const double Tall = Random.FRandRange(0.25, 0.75);
		Blades.Add(FTransform(FRotator(Random.FRandRange(-14.0, 14.0), Random.FRandRange(0.0, 360.0), 0.0), FVector(X, Y, HeightAt(X, Y) + Tall * 45.0), FVector(0.16, 0.16, Tall)));
	}
	Grass->AddInstances(Blades, false);

	UHierarchicalInstancedStaticMeshComponent* Reeds = MakeField(EShape::Cylinder, ReedColor, 30000.0f);
	TArray<FTransform> Stems;
	for (const MissionEntity& Entity : Run.entities())
	{
		const MissionEntityDef& Thing = Def.entities[Entity.def];
		if (Thing.kind != "reeds" && Thing.kind != "reeds_edge")
		{
			continue;
		}
		for (int32 Index = 0; Index < 130; ++Index)
		{
			const double Angle = Random.FRandRange(0.0, 2.0 * UE_DOUBLE_PI);
			// Thick at the edge, thin in the middle, so the player can still see out.
			const double Distance = Thing.radius * FMath::Sqrt(Random.FRandRange(0.12, 1.1));
			const double Tall = Random.FRandRange(1.5, 2.5);
			Stems.Add(FTransform(FRotator(Random.FRandRange(-6.0, 6.0), Random.FRandRange(0.0, 360.0), 0.0),
				FVector(Entity.at.x + Distance * FMath::Cos(Angle), Entity.at.y + Distance * FMath::Sin(Angle), Tall * 50.0), FVector(0.045, 0.045, Tall)));
		}
	}
	Reeds->AddInstances(Stems, false);

	for (const MissionEntity& Entity : Run.entities())
	{
		const MissionEntityDef& Thing = Def.entities[Entity.def];
		const FVector Place(Entity.at.x, Entity.at.y, HeightAt(Entity.at.x, Entity.at.y));
		USceneComponent* Group = MakeGroup(Place, Random.FRandRange(0.0f, 360.0f));
		DressEntity(Group, ToString(Thing.kind), static_cast<float>(Thing.radius), Random);
		EntityGroups.Add(Group);
		USceneComponent* Marker = MakeGroup(Place + FVector(0.0, 0.0, Thing.radius > 250 ? 260.0 : 150.0), 45.0f);
		AddPart(Marker, EShape::Cube, FVector::ZeroVector, FVector(14.0, 14.0, 14.0), MarkColor, FRotator(45.0, 0.0, 45.0));
		EntityMarkers.Add(Marker);
	}
	for (const MissionAgent& Agent : Run.agents())
	{
		USceneComponent* Group = MakeGroup(FVector(Agent.at.x, Agent.at.y, 0.0), 0.0f);
		DressAgent(Group, ToString(Def.agents[Agent.def].kind));
		AgentGroups.Add(Group);
	}
}

void ARadiciMissionStage::DressEntity(USceneComponent* Group, const FString& Kind, float Radius, FRandomStream& Random)
{
	const double R = Radius;
	auto Scatter = [&](EShape Shape, int32 Count, double Spread, double Height, const FVector& Size, const FLinearColor& Color, double Lean)
	{
		for (int32 Index = 0; Index < Count; ++Index)
		{
			const FVector Place(Random.FRandRange(-Spread, Spread), Random.FRandRange(-Spread, Spread), Height);
			AddPart(Group, Shape, Place, Size, Color, FRotator(Random.FRandRange(-Lean, Lean), Random.FRandRange(0.0, 360.0), 0.0));
		}
	};

	if (Kind == TEXT("stone"))
	{
		AddPart(Group, EShape::Cube, FVector(0.0, 0.0, 130.0), FVector(110.0, 80.0, 300.0), StoneColor, FRotator(4.0, 0.0, 6.0));
		AddPart(Group, EShape::Sphere, FVector(0.0, 0.0, 275.0), FVector(125.0, 95.0, 90.0), StoneColor);
	}
	else if (Kind == TEXT("flat_stone"))
	{
		AddPart(Group, EShape::Cylinder, FVector(0.0, 0.0, 22.0), FVector(R * 1.5, R * 1.1, 46.0), StoneColor);
		Scatter(EShape::Sphere, 9, R * 0.95, 3.0, FVector(10.0, 7.0, 5.0), FLinearColor(0.55f, 0.52f, 0.46f), 0.0);
	}
	else if (Kind == TEXT("boulder"))
	{
		// A ring of rocks with room in the middle: cover from every side.
		for (int32 Index = 0; Index < 5; ++Index)
		{
			const double Angle = Index * 2.0 * UE_DOUBLE_PI / 5.0;
			const double Size = Random.FRandRange(150.0, 230.0);
			AddPart(Group, EShape::Sphere, FVector(R * 0.8 * FMath::Cos(Angle), R * 0.8 * FMath::Sin(Angle), Size * 0.25), FVector(Size, Size * 0.8, Size * 0.9), StoneColor, FRotator(0.0, Angle * 57.0, 0.0));
		}
	}
	else if (Kind == TEXT("water"))
	{
		AddPart(Group, EShape::Cylinder, FVector(0.0, 0.0, 0.0), FVector(R * 2.0, R * 2.0, 6.0), FLinearColor(0.03f, 0.10f, 0.14f));
		AddPart(Group, EShape::Cube, FVector(0.0, 0.0, 0.0), FVector(R * 16.0, R * 0.8, 5.0), FLinearColor(0.03f, 0.10f, 0.14f));
	}
	else if (Kind == TEXT("mud") || Kind == TEXT("fork") || Kind == TEXT("hollow_wet") || Kind == TEXT("trampled_grass"))
	{
		AddPart(Group, EShape::Cylinder, FVector(0.0, 0.0, 0.0), FVector(R * 2.2, R * 1.8, 5.0), MudColor);
		if (Kind == TEXT("fork"))
		{
			for (int32 Way = -1; Way <= 1; ++Way)
			{
				AddPart(Group, EShape::Cube, FVector(R * 1.6, Way * R * 1.1, 0.0), FVector(R * 3.0, 70.0, 5.0), MudColor, FRotator(0.0, Way * 35.0, 0.0));
			}
		}
	}
	else if (Kind == TEXT("hollow_dry"))
	{
		AddPart(Group, EShape::Cylinder, FVector(0.0, 0.0, 0.0), FVector(R * 1.7, R * 1.7, 5.0), FLinearColor(0.24f, 0.19f, 0.12f));
		// The ledge: a slab on two rocks, open on one side.
		AddPart(Group, EShape::Cube, FVector(-R * 0.45, 0.0, 195.0), FVector(R * 0.9, R * 1.5, 45.0), StoneColor, FRotator(-5.0, 0.0, 0.0));
		AddPart(Group, EShape::Cube, FVector(-R * 0.8, 0.0, 90.0), FVector(60.0, R * 1.5, 200.0), StoneColor);
		AddPart(Group, EShape::Sphere, FVector(-R * 0.3, R * 0.72, 70.0), FVector(170.0, 110.0, 230.0), StoneColor);
	}
	else if (Kind == TEXT("windbreak"))
	{
		// Its branches appear one layer at a time; see ShowRun.
		for (int32 Layer = 0; Layer < 3; ++Layer)
		{
			USceneComponent* Wall = MakeGroup(FVector::ZeroVector, 0.0f);
			Wall->AttachToComponent(Group, FAttachmentTransformRules::KeepRelativeTransform);
			for (int32 Index = 0; Index < 11; ++Index)
			{
				AddPart(Wall, EShape::Cylinder, FVector(Layer * 14.0, (Index - 5) * 26.0 + Layer * 8.0, 55.0 + Layer * 22.0), FVector(8.0, 8.0, 120.0 + Layer * 40.0), Index % 3 ? WoodColor : StrawColor, FRotator(0.0, 0.0, (Index % 2 ? 9.0 : -9.0)));
			}
		}
	}
	else if (Kind == TEXT("branch"))
	{
		Scatter(EShape::Cylinder, 3, 25.0, 6.0, FVector(6.0, 6.0, 130.0), WoodColor, 0.0);
		for (USceneComponent* Part : Group->GetAttachChildren())
		{
			Part->SetRelativeRotation(FRotator(88.0, Random.FRandRange(0.0, 360.0), 0.0));
		}
	}
	else if (Kind == TEXT("grass"))
	{
		Scatter(EShape::Cone, 9, 35.0, 40.0, FVector(16.0, 16.0, 90.0), StrawColor, 16.0);
	}
	else if (Kind == TEXT("berry_dark") || Kind == TEXT("berry_pale"))
	{
		const FLinearColor Berry = Kind == TEXT("berry_dark") ? FLinearColor(0.12f, 0.01f, 0.10f) : FLinearColor(0.72f, 0.66f, 0.45f);
		AddPart(Group, EShape::Sphere, FVector(0.0, 0.0, 40.0), FVector(120.0, 110.0, 95.0), FLinearColor(0.07f, 0.13f, 0.05f));
		for (int32 Index = 0; Index < 16; ++Index)
		{
			const FVector Out = Random.VRand();
			AddPart(Group, EShape::Sphere, FVector(Out.X * 58.0, Out.Y * 53.0, 42.0 + FMath::Abs(Out.Z) * 44.0), FVector(9.0), Berry);
		}
	}
	else if (Kind == TEXT("root"))
	{
		Scatter(EShape::Cone, 5, 14.0, 20.0, FVector(20.0, 20.0, 46.0), FLinearColor(0.12f, 0.24f, 0.08f), 26.0);
		AddPart(Group, EShape::Sphere, FVector(0.0, 0.0, 4.0), FVector(26.0, 22.0, 18.0), FLinearColor(0.42f, 0.28f, 0.16f));
	}
	else if (Kind == TEXT("mussel"))
	{
		AddPart(Group, EShape::Cylinder, FVector(0.0, 0.0, 0.0), FVector(130.0, 110.0, 5.0), FLinearColor(0.03f, 0.10f, 0.14f));
		Scatter(EShape::Sphere, 5, 26.0, 5.0, FVector(18.0, 10.0, 8.0), FLinearColor(0.05f, 0.06f, 0.11f), 20.0);
	}
	else if (Kind == TEXT("sign") || Kind == TEXT("print_small") || Kind == TEXT("sign_child"))
	{
		const double Foot = Kind == TEXT("sign") ? 1.0 : 0.6;
		AddPart(Group, EShape::Cylinder, FVector(0.0, 0.0, 0.0), FVector(190.0, 150.0, 4.0), FLinearColor(0.16f, 0.13f, 0.09f));
		for (int32 Index = 0; Index < 4; ++Index)
		{
			const double Side = Index % 2 ? 12.0 : -12.0;
			AddPart(Group, EShape::Sphere, FVector(Index * 42.0 - 62.0, Side, 1.5), FVector(25.0, 10.0, 4.0) * Foot, FLinearColor(0.03f, 0.02f, 0.02f));
			AddPart(Group, EShape::Sphere, FVector(Index * 42.0 - 62.0 + 15.0 * Foot, Side, 1.5), FVector(9.0, 13.0, 4.0) * Foot, FLinearColor(0.03f, 0.02f, 0.02f));
		}
	}
	else if (Kind == TEXT("reed_broken"))
	{
		Scatter(EShape::Cylinder, 8, 45.0, 42.0, FVector(5.0, 5.0, 95.0), ReedColor, 55.0);
	}
	else if (Kind == TEXT("reed_ring"))
	{
		for (int32 Index = 0; Index < 10; ++Index)
		{
			const double Angle = Index * 36.0;
			AddPart(Group, EShape::Cylinder, FVector(7.0 * FMath::Cos(FMath::DegreesToRadians(Angle)), 7.0 * FMath::Sin(FMath::DegreesToRadians(Angle)), 4.0), FVector(2.0, 2.0, 5.5), StrawColor, FRotator(0.0, Angle, 90.0));
		}
	}
	else if (Kind == TEXT("digging_stick"))
	{
		AddPart(Group, EShape::Cylinder, FVector(0.0, 0.0, 5.0), FVector(5.0, 5.0, 115.0), WoodColor, FRotator(88.0, 0.0, 0.0));
	}
	else if (Kind == TEXT("camp"))
	{
		for (int32 Index = 0; Index < 4; ++Index)
		{
			const double Angle = FMath::DegreesToRadians(Index * 75.0);
			AddPart(Group, EShape::Cone, FVector(R * 1.7 * FMath::Cos(Angle), R * 1.7 * FMath::Sin(Angle), 85.0), FVector(330.0, 330.0, 190.0), Index % 2 ? HideColor : StrawColor);
		}
		Scatter(EShape::Sphere, 7, R * 0.7, 8.0, FVector(40.0, 34.0, 26.0), StoneColor, 0.0);
	}
}

void ARadiciMissionStage::DressAgent(USceneComponent* Group, const FString& Kind)
{
	if (Kind == TEXT("hyena"))
	{
		const FLinearColor Fur(0.20f, 0.15f, 0.09f);
		AddPart(Group, EShape::Sphere, FVector(0.0, 0.0, 72.0), FVector(125.0, 42.0, 50.0), Fur, FRotator(9.0, 0.0, 0.0));
		AddPart(Group, EShape::Sphere, FVector(68.0, 0.0, 88.0), FVector(50.0, 30.0, 32.0), Fur);
		for (int32 Leg = 0; Leg < 4; ++Leg)
		{
			AddPart(Group, EShape::Cylinder, FVector(Leg < 2 ? 40.0 : -38.0, Leg % 2 ? 13.0 : -13.0, 30.0), FVector(9.0, 9.0, 62.0), Fur);
		}
		for (int32 Side = -1; Side <= 1; Side += 2)
		{
			AddPart(Group, EShape::Cone, FVector(60.0, Side * 10.0, 110.0), FVector(13.0, 13.0, 20.0), Fur);
			AddPart(Group, EShape::Sphere, FVector(90.0, Side * 7.0, 93.0), FVector(5.0), FLinearColor(1.0f, 0.95f, 0.45f));
		}
		return;
	}
	if (Kind == TEXT("bird"))
	{
		for (int32 Index = 0; Index < 5; ++Index)
		{
			const FVector Place(Index * 38.0 - 76.0, (Index % 3) * 34.0 - 30.0, 130.0 + (Index % 2) * 34.0);
			AddPart(Group, EShape::Sphere, Place, FVector(20.0, 11.0, 11.0), FLinearColor(0.06f, 0.05f, 0.05f));
			AddPart(Group, EShape::Cube, Place, FVector(8.0, 40.0, 1.5), FLinearColor(0.06f, 0.05f, 0.05f));
		}
		return;
	}
	// People: a hide cloak, a head, hair. Children are the same shape, smaller.
	const double Scale = Kind == TEXT("child") ? 0.62 : Kind == TEXT("oru") ? 0.92 : 1.0;
	const FLinearColor Hair = Kind == TEXT("oru") ? FLinearColor(0.48f, 0.47f, 0.45f) : FLinearColor(0.05f, 0.03f, 0.02f);
	AddPart(Group, EShape::Cone, FVector(0.0, 0.0, 74.0 * Scale), FVector(78.0, 78.0, 152.0) * Scale, HideColor);
	AddPart(Group, EShape::Sphere, FVector(0.0, 0.0, 128.0 * Scale), FVector(52.0, 62.0, 34.0) * Scale, HideColor);
	AddPart(Group, EShape::Sphere, FVector(2.0, 0.0, 154.0 * Scale), FVector(25.0, 22.0, 29.0) * FMath::Lerp(1.0, Scale, 0.6), SkinColor);
	AddPart(Group, EShape::Sphere, FVector(-3.0, 0.0, 159.0 * Scale), FVector(29.0, 27.0, 29.0) * FMath::Lerp(1.0, Scale, 0.6), Hair);
	for (int32 Side = -1; Side <= 1; Side += 2)
	{
		AddPart(Group, EShape::Cylinder, FVector(16.0, Side * 28.0, 98.0) * Scale, FVector(9.0, 9.0, 62.0) * Scale, SkinColor, FRotator(-28.0, 0.0, 0.0));
	}
	if (Kind == TEXT("oru"))
	{
		AddPart(Group, EShape::Cylinder, FVector(34.0, 30.0, 62.0), FVector(5.0, 5.0, 128.0), WoodColor);
	}
}

// The Immortal exactly as made in the character editor, in a plain hide tunic.
void ARadiciMissionStage::BuildPlayer()
{
	FRadiciCharacterEditorState Saved;
	FString Error;
	if (!Saved.Load(Error))
	{
		UE_LOG(LogRadici, Error, TEXT("Missions: %s"), *Error);
		return;
	}
	Saved.SetCharacterIndex(0);
	FText Ignored;
	Saved.LoadSaved(Ignored);
	radici::character::BuildOptions Options;
	Options.cell = 0.8f;
	Options.parallel_for = RadiciMakeParallelFor();
	const radici::character::BodyMesh Built = radici::character::build_body(Saved.Table(), Saved.CurrentPreset(), Options);
	RadiciFillBodyMesh(*PlayerBody, Built, [this](int32, const FLinearColor& Color) -> UMaterialInterface* { return Tint(Color); });

	const double Height = FMath::Max(Built.layout.height, 100.0f);
	EyeHeight = static_cast<float>(Height * 0.93);
	auto Wear = [this](EShape Shape, const FVector& Location, const FVector& Size)
	{
		UStaticMeshComponent* Part = NewObject<UStaticMeshComponent>(this);
		Part->SetupAttachment(PlayerRoot);
		Part->SetStaticMesh(MeshOf(Shape));
		Part->SetMaterial(0, Tint(HideColor));
		Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Part->SetRelativeLocation(Location);
		Part->SetRelativeScale3D(Size / 100.0);
		Part->RegisterComponent();  // stays with the body, not with one mission
	};
	const double Width = Height * 0.29;
	Wear(EShape::Cylinder, FVector(0.0, 0.0, Height * 0.60), FVector(Width * 0.86, Width * 1.12, Height * 0.38));
	Wear(EShape::Cone, FVector(0.0, 0.0, Height * 0.50), FVector(Width * 1.25, Width * 1.5, Height * 0.48));
}

void ARadiciMissionStage::ShowRun(const MissionRun& Run, float DeltaSeconds)
{
	const MissionDef& Def = Run.def();
	const FVector2D Player(Run.player().x, Run.player().y);
	for (int32 Index = 0; Index < EntityGroups.Num(); ++Index)
	{
		const MissionEntity& Entity = Run.entities()[Index];
		const MissionEntityDef& Thing = Def.entities[Entity.def];
		const std::string& Kind = Thing.kind;
		// Picked things disappear; signs and places stay.
		const bool bTaken = Thing.uses > 0 && Entity.used >= Thing.uses &&
			(Kind == "branch" || Kind == "grass" || Kind == "root" || Kind == "mussel" || Kind == "reed_ring" || Kind == "digging_stick" || Kind == "berry_dark" || Kind == "berry_pale");
		EntityGroups[Index]->SetVisibility(Run.entityPresent(Index) && !bTaken, true);
		if (Kind == "windbreak")
		{
			const TArray<TObjectPtr<USceneComponent>>& Walls = EntityGroups[Index]->GetAttachChildren();
			for (int32 Layer = 0; Layer < Walls.Num(); ++Layer)
			{
				Walls[Layer]->SetVisibility(Layer < Entity.used, true);
			}
		}
		const bool bNear = FVector2D::DistSquared(Player, FVector2D(Entity.at.x, Entity.at.y)) < FMath::Square(2500.0);
		EntityMarkers[Index]->SetVisibility(bNear && Run.entityUsable(Index), true);
		EntityMarkers[Index]->AddLocalRotation(FRotator(0.0, 90.0 * DeltaSeconds, 0.0));
	}
	for (int32 Index = 0; Index < AgentGroups.Num(); ++Index)
	{
		const MissionAgent& Agent = Run.agents()[Index];
		USceneComponent* Group = AgentGroups[Index];
		Group->SetVisibility(Run.agentPresent(Index), true);
		const FVector Target(Agent.at.x, Agent.at.y, HeightAt(Agent.at.x, Agent.at.y));
		const FVector Before = Group->GetComponentLocation();
		const bool bJump = FVector::DistSquared(Before, Target) > FMath::Square(1000.0);
		Group->SetWorldLocation(bJump ? Target : FMath::VInterpTo(Before, Target, DeltaSeconds, 9.0f));
		FVector Facing = Target - Before;
		if (Facing.SizeSquared2D() < 9.0)
		{
			Facing = FVector(Player, 0.0) - Target;  // standing still: looks at whoever is there
			if (Agent.mood == AgentMood::Calm && Facing.SizeSquared2D() > FMath::Square(400.0))
			{
				continue;
			}
		}
		Group->SetWorldRotation(FMath::RInterpTo(Group->GetComponentRotation(), FRotator(0.0, Facing.Rotation().Yaw, 0.0), DeltaSeconds, 6.0f));
	}
	SetHour(static_cast<float>(Run.clockMs()) / kMissionMsPerTick);
}

void ARadiciMissionStage::SetPlayer(const FVector2D& Place, float Yaw, bool bCrouch, float Speed, float DeltaSeconds)
{
	PlayerPlace = FVector(Place, HeightAt(Place.X, Place.Y));
	PlayerYaw = Yaw;
	CrouchAmount = FMath::FInterpTo(CrouchAmount, bCrouch ? 1.0f : 0.0f, DeltaSeconds, 8.0f);
	StepPhase = Speed > 1.0f ? StepPhase + Speed * DeltaSeconds * 0.045f : 0.0f;
	const double Bob = FMath::Abs(FMath::Sin(StepPhase)) * 4.0;
	PlayerRoot->SetWorldLocationAndRotation(PlayerPlace + FVector(0.0, 0.0, Bob), FRotator(-10.0 * CrouchAmount, Yaw, FMath::Sin(StepPhase) * 2.0));
	PlayerRoot->SetWorldScale3D(FVector(1.0, 1.0, 1.0 - 0.32 * CrouchAmount));
}

void ARadiciMissionStage::SetPlayerPose(bool bVisible, float LyingDegrees)
{
	PlayerRoot->SetVisibility(bVisible, true);
	PlayerRoot->SetWorldScale3D(FVector::OneVector);
	PlayerRoot->SetWorldLocationAndRotation(FVector(0.0, 0.0, HeightAt(0.0, 0.0) + 14.0 * LyingDegrees / 90.0), FRotator(LyingDegrees, 0.0, 0.0));
}

void ARadiciMissionStage::FollowPlayer(float ViewYaw, float ViewPitch)
{
	const FRotator View(ViewPitch, ViewYaw, 0.0);
	const FVector Pivot = PlayerPlace + FVector(0.0, 0.0, EyeHeight * (1.0 - 0.3 * CrouchAmount));
	FVector Location = Pivot - View.Vector() * 380.0 + FRotationMatrix(View).GetScaledAxis(EAxis::Y) * 45.0;
	Location.Z = FMath::Max(Location.Z, HeightAt(Location.X, Location.Y) + 35.0);
	Camera->SetWorldLocationAndRotation(Location, View);
}

void ARadiciMissionStage::SetFilmView(const FVector& From, const FVector& Aim)
{
	Camera->SetWorldLocationAndRotation(From, (Aim - From).Rotation());
}

// Sun from 6 to 19, moonlight for the rest. Autumn: low and warm at both ends.
void ARadiciMissionStage::SetHour(float Hour)
{
	const float Clock = FMath::Fmod(Hour, 24.0f);
	const float Day = FMath::SmoothStep(4.6f, 7.0f, Clock) * (1.0f - FMath::SmoothStep(17.6f, 20.0f, Clock));
	const float Arc = FMath::Clamp((Clock - 5.0f) / 14.5f, 0.0f, 1.0f);
	const float Low = 1.0f - FMath::Sin(Arc * UE_PI);
	const bool bMoon = Day < 0.02f;
	const double SunPitch = -FMath::Max(4.0, 46.0 * FMath::Sin(Arc * UE_PI));
	Sun->SetWorldRotation(bMoon ? FRotator(-38.0, 130.0, 0.0) : FRotator(SunPitch, -100.0 + 190.0 * Arc, 0.0));
	Sun->SetIntensity(bMoon ? 0.10f : FMath::Max(0.10f, 3.4f * Day));
	Sun->SetLightColor(bMoon ? FLinearColor(0.55f, 0.68f, 1.0f) : FMath::Lerp(FLinearColor(1.0f, 0.96f, 0.90f), FLinearColor(1.0f, 0.66f, 0.40f), Low));
	Sky->SetIntensity(1.0f);
}
