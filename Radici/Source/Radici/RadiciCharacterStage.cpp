#include "RadiciCharacterStage.h"

#include "Radici.h"
#include "RadiciCharacterEditorState.h"

#include "Async/ParallelFor.h"
#include "Camera/CameraComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/GameViewportClient.h"
#include "Engine/World.h"
#include "HAL/PlatformTime.h"
#include "Materials/Material.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "ProceduralMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

#include <functional>

namespace
{
	constexpr float DraftCellSize = 1.0f;       // cm, while a slider moves
	constexpr float FinalCellSize = 0.5f;       // cm, once it rests
	constexpr double FinalDelaySeconds = 0.3;   // how long a slider must rest before the fine mesh
	constexpr float CameraFieldOfView = 32.0f;  // horizontal, in degrees
	constexpr double StudioRadius = 1200.0;     // cm, floor and dome
	constexpr double FloorHeight = -0.1;        // just under the soles

	// Lets the character core spread its work over Unreal's worker threads.
	radici::character::ParallelFor MakeParallelFor()
	{
		return [](int ItemCount, const std::function<void(int)>& Work)
		{
			ParallelFor(ItemCount, [&Work](int32 Item) { Work(Item); }, EParallelForFlags::Unbalanced);
		};
	}

	// Unreal draws the side of a triangle from which its corners A, B, C run clockwise, that is the
	// side (B - A) x (C - A) points away from. This adds the triangle so that it is seen from Facing.
	void AddFacingTriangle(TArray<int32>& Triangles, const TArray<FVector>& Positions, int32 A, int32 B, int32 C, const FVector& Facing)
	{
		const FVector Cross = FVector::CrossProduct(Positions[B] - Positions[A], Positions[C] - Positions[A]);
		Triangles.Add(A);
		if (FVector::DotProduct(Cross, Facing) > 0.0)
		{
			Triangles.Add(C);
			Triangles.Add(B);
		}
		else
		{
			Triangles.Add(B);
			Triangles.Add(C);
		}
	}
}

ARadiciCharacterStage::ARadiciCharacterStage()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SceneRoot->SetMobility(EComponentMobility::Movable);
	SetRootComponent(SceneRoot);

	Backdrop = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Backdrop"));
	Backdrop->SetupAttachment(SceneRoot);
	Backdrop->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	// The dome surrounds the lights' path, so it must not block them.
	Backdrop->SetCastShadow(false);

	Turntable = CreateDefaultSubobject<USceneComponent>(TEXT("Turntable"));
	Turntable->SetupAttachment(SceneRoot);

	BodyMesh = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("BodyMesh"));
	BodyMesh->SetupAttachment(Turntable);
	BodyMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SceneRoot);
	Camera->SetFieldOfView(CameraFieldOfView);
	Camera->PostProcessSettings.bOverride_MotionBlurAmount = true;
	Camera->PostProcessSettings.MotionBlurAmount = 0.0f;

	// A portrait setup: a warm key from the camera's left, a cool fill from its right, a rim from
	// behind and a weak bounce from below. Only the key casts shadows. The camera looks along -X, so
	// +Y is on the left of the screen.
	KeyLight = MakeLight(TEXT("KeyLight"), FRotator(-35.0, -138.0, 0.0), 10.0f, FLinearColor(1.0f, 0.95f, 0.88f), true);
	FillLight = MakeLight(TEXT("FillLight"), FRotator(-14.0, 135.0, 0.0), 3.5f, FLinearColor(0.86f, 0.91f, 1.0f), false);
	RimLight = MakeLight(TEXT("RimLight"), FRotator(-39.0, -27.0, 0.0), 6.0f, FLinearColor(0.95f, 0.97f, 1.0f), false);
	BounceLight = MakeLight(TEXT("BounceLight"), FRotator(73.0, 180.0, 0.0), 1.2f, FLinearColor(1.0f, 0.9f, 0.8f), false);

	// The engine's plain material, tinted per surface through its Color parameter. The real skin, eye
	// and hair materials come with the sculpted base bodies.
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> BasicShapeMaterial(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	if (BasicShapeMaterial.Succeeded())
	{
		BaseMaterial = BasicShapeMaterial.Object;
	}
}

UDirectionalLightComponent* ARadiciCharacterStage::MakeLight(FName ComponentName, const FRotator& Direction, float Lux, const FLinearColor& LightColor, bool bShadows)
{
	UDirectionalLightComponent* NewLight = CreateDefaultSubobject<UDirectionalLightComponent>(ComponentName);
	NewLight->SetupAttachment(SceneRoot);
	NewLight->SetMobility(EComponentMobility::Movable);
	NewLight->SetRelativeRotation(Direction);
	NewLight->SetIntensity(Lux);
	NewLight->SetLightColor(LightColor);
	NewLight->SetCastShadows(bShadows);
	return NewLight;
}

void ARadiciCharacterStage::SetEditorState(TSharedPtr<FRadiciCharacterEditorState> InState)
{
	EditorState = InState;
	BuiltRevision = 0;
	bFinalPending = false;
}

void ARadiciCharacterStage::BeginPlay()
{
	Super::BeginPlay();
	BuildBackdrop();
}

void ARadiciCharacterStage::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!EditorState.IsValid() || !EditorState->IsLoaded())
	{
		return;
	}

	const uint32 StateRevision = EditorState->GetRevision();
	if (StateRevision != BuiltRevision)
	{
		BuiltRevision = StateRevision;
		const bool bDraft = EditorState->WasLastChangeContinuous();
		BuildBody(bDraft ? DraftCellSize : FinalCellSize);
		bFinalPending = bDraft;
	}
	else if (bFinalPending && FPlatformTime::Seconds() - EditorState->GetLastChangeTime() > FinalDelaySeconds)
	{
		BuildBody(FinalCellSize);
		bFinalPending = false;
	}

	Turntable->SetRelativeRotation(FRotator(0.0, EditorState->GetModelYaw(), 0.0));
	UpdateCamera(DeltaSeconds);
}

void ARadiciCharacterStage::BuildBackdrop()
{
	const TArray<FVector2D> NoUVs;
	const TArray<FLinearColor> NoColors;
	const TArray<FProcMeshTangent> NoTangents;
	const FVector Center(0.0, 0.0, FloorHeight);
	constexpr int32 Segments = 96;

	// Section 0: the floor, a dark disc.
	{
		TArray<FVector> Positions;
		TArray<FVector> Normals;
		TArray<int32> Triangles;
		Positions.Add(Center);
		Normals.Add(FVector::UpVector);
		for (int32 Segment = 0; Segment < Segments; ++Segment)
		{
			const double Angle = 2.0 * UE_DOUBLE_PI * static_cast<double>(Segment) / Segments;
			Positions.Add(Center + FVector(StudioRadius * FMath::Cos(Angle), StudioRadius * FMath::Sin(Angle), 0.0));
			Normals.Add(FVector::UpVector);
		}
		for (int32 Segment = 0; Segment < Segments; ++Segment)
		{
			AddFacingTriangle(Triangles, Positions, 0, 1 + Segment, 1 + (Segment + 1) % Segments, FVector::UpVector);
		}
		Backdrop->CreateMeshSection_LinearColor(0, Positions, Triangles, Normals, NoUVs, NoColors, NoTangents, false);
		Backdrop->SetMaterial(0, GetSectionMaterial(BackdropMaterials, 0, FLinearColor(0.07f, 0.07f, 0.075f)));
	}

	// Section 1: the dome, a half sphere seen from inside, so the background is lit like a studio wall.
	{
		constexpr int32 Rings = 24;
		TArray<FVector> Positions;
		TArray<FVector> Normals;
		TArray<int32> Triangles;
		for (int32 Ring = 0; Ring <= Rings; ++Ring)
		{
			const double Elevation = 0.5 * UE_DOUBLE_PI * static_cast<double>(Ring) / Rings;
			for (int32 Segment = 0; Segment <= Segments; ++Segment)
			{
				const double Azimuth = 2.0 * UE_DOUBLE_PI * static_cast<double>(Segment) / Segments;
				const FVector Outward(FMath::Cos(Elevation) * FMath::Cos(Azimuth), FMath::Cos(Elevation) * FMath::Sin(Azimuth), FMath::Sin(Elevation));
				Positions.Add(Center + Outward * StudioRadius);
				Normals.Add(-Outward);
			}
		}
		const int32 RowLength = Segments + 1;
		for (int32 Ring = 0; Ring < Rings; ++Ring)
		{
			for (int32 Segment = 0; Segment < Segments; ++Segment)
			{
				const int32 Corner = Ring * RowLength + Segment;
				const FVector Inward = (Center - Positions[Corner]).GetSafeNormal();
				AddFacingTriangle(Triangles, Positions, Corner, Corner + 1, Corner + RowLength + 1, Inward);
				AddFacingTriangle(Triangles, Positions, Corner, Corner + RowLength + 1, Corner + RowLength, Inward);
			}
		}
		Backdrop->CreateMeshSection_LinearColor(1, Positions, Triangles, Normals, NoUVs, NoColors, NoTangents, false);
		Backdrop->SetMaterial(1, GetSectionMaterial(BackdropMaterials, 1, FLinearColor(0.20f, 0.205f, 0.215f)));
	}
}

void ARadiciCharacterStage::BuildBody(float CellSize)
{
	radici::character::BuildOptions Options;
	Options.cell = CellSize;
	Options.parallel_for = MakeParallelFor();

	const double StartSeconds = FPlatformTime::Seconds();
	const radici::character::BodyMesh Built = radici::character::build_body(EditorState->Table(), EditorState->CurrentPreset(), Options);
	const double BuildMilliseconds = (FPlatformTime::Seconds() - StartSeconds) * 1000.0;

	const TArray<FVector2D> NoUVs;
	const TArray<FLinearColor> NoColors;
	const TArray<FProcMeshTangent> NoTangents;
	TArray<FVector> Positions;
	TArray<FVector> Normals;
	TArray<int32> Triangles;
	int32 TriangleCount = 0;

	BodyMesh->ClearAllMeshSections();
	for (size_t SectionIndex = 0; SectionIndex < Built.sections.size(); ++SectionIndex)
	{
		const radici::character::MeshSection& Section = Built.sections[SectionIndex];
		Positions.Reset(static_cast<int32>(Section.positions.size()));
		Normals.Reset(static_cast<int32>(Section.normals.size()));
		Triangles.Reset(static_cast<int32>(Section.indices.size()));
		for (const radici::character::Vec3& SourcePoint : Section.positions)
		{
			Positions.Add(FVector(SourcePoint.x, SourcePoint.y, SourcePoint.z));
		}
		for (const radici::character::Vec3& SourceNormal : Section.normals)
		{
			Normals.Add(FVector(SourceNormal.x, SourceNormal.y, SourceNormal.z));
		}
		// The core winds triangles so that (v1 - v0) x (v2 - v0) points out of the body; Unreal draws
		// the side that cross product points away from (see AddFacingTriangle), so swap two corners.
		for (size_t Corner = 0; Corner + 2 < Section.indices.size(); Corner += 3)
		{
			Triangles.Add(static_cast<int32>(Section.indices[Corner]));
			Triangles.Add(static_cast<int32>(Section.indices[Corner + 2]));
			Triangles.Add(static_cast<int32>(Section.indices[Corner + 1]));
		}
		const int32 MeshSectionIndex = static_cast<int32>(SectionIndex);
		BodyMesh->CreateMeshSection_LinearColor(MeshSectionIndex, Positions, Triangles, Normals, NoUVs, NoColors, NoTangents, false);
		const FLinearColor SurfaceColor(Section.color.r, Section.color.g, Section.color.b);
		BodyMesh->SetMaterial(MeshSectionIndex, GetSectionMaterial(BodyMaterials, static_cast<int32>(Section.surface), SurfaceColor));
		TriangleCount += Triangles.Num() / 3;
	}

	const radici::character::Layout& BodyLayout = Built.layout;
	HeadCenter = FVector(BodyLayout.head_center.x, BodyLayout.head_center.y, BodyLayout.head_center.z);
	FigureHeight = FMath::Max(BodyLayout.height, 100.0f);
	HeadHeight = FMath::Max(BodyLayout.head_height, 15.0f);

	UE_LOG(LogRadici, Verbose, TEXT("Body with %.1f cm cells: %d triangles in %.0f ms"), CellSize, TriangleCount, BuildMilliseconds);
}

void ARadiciCharacterStage::UpdateCamera(float DeltaSeconds)
{
	SmoothedZoom = FMath::FInterpTo(SmoothedZoom, EditorState->GetZoom(), DeltaSeconds, 8.0f);

	double Aspect = 16.0 / 9.0;
	if (UWorld* World = GetWorld())
	{
		if (UGameViewportClient* ViewportClient = World->GetGameViewport())
		{
			FVector2D ViewportSize(0.0, 0.0);
			ViewportClient->GetViewportSize(ViewportSize);
			if (ViewportSize.X > 1.0 && ViewportSize.Y > 1.0)
			{
				Aspect = ViewportSize.X / ViewportSize.Y;
			}
		}
	}

	// Zoom 0 frames the whole body with a margin, zoom 1 about two and a half head heights around the
	// face; in between, the distance changes evenly in steps and the aim slides up to the face.
	const double TanHalfWidth = FMath::Tan(FMath::DegreesToRadians(static_cast<double>(CameraFieldOfView) * 0.5));
	const double TanHalfHeight = TanHalfWidth / Aspect;
	const double FullDistance = static_cast<double>(FigureHeight) * 1.22 * 0.5 / TanHalfHeight;
	const double FaceDistance = static_cast<double>(HeadHeight) * 2.6 * 0.5 / TanHalfHeight;
	const double ZoomAmount = FMath::Clamp(static_cast<double>(SmoothedZoom), 0.0, 1.0);
	const double ViewDistance = FullDistance * FMath::Pow(FaceDistance / FullDistance, ZoomAmount);

	const FVector BodyAim(0.0, 0.0, static_cast<double>(FigureHeight) * 0.5);
	const FVector FaceAim = Turntable->GetComponentTransform().TransformPosition(HeadCenter);
	const FVector Aim = FMath::Lerp(BodyAim, FaceAim, FMath::SmoothStep(0.0, 1.0, ZoomAmount));

	const FRotator ViewRotation(static_cast<double>(EditorState->GetCameraPitch()), 180.0, 0.0);
	const FQuat ViewQuat = ViewRotation.Quaternion();
	// Move the camera sideways so the body sits in the middle of the screen area the panel leaves free.
	const double VisibleWidth = 2.0 * ViewDistance * TanHalfWidth;
	const double SideShift = 0.5 * static_cast<double>(EditorState->GetPanelFraction()) * VisibleWidth;
	FVector ViewLocation = Aim - ViewQuat.GetForwardVector() * ViewDistance - ViewQuat.GetRightVector() * SideShift;
	ViewLocation.Z = FMath::Max(ViewLocation.Z, 10.0);
	Camera->SetWorldLocationAndRotation(ViewLocation, ViewRotation);
}

UMaterialInstanceDynamic* ARadiciCharacterStage::GetSectionMaterial(TArray<TObjectPtr<UMaterialInstanceDynamic>>& Pool, int32 Slot, const FLinearColor& BaseColor)
{
	static const FName ColorParameter(TEXT("Color"));
	while (Pool.Num() <= Slot)
	{
		Pool.Add(nullptr);
	}
	UMaterialInstanceDynamic* Instance = Pool[Slot];
	if (!Instance)
	{
		UMaterialInterface* Parent = BaseMaterial ? BaseMaterial.Get() : static_cast<UMaterialInterface*>(UMaterial::GetDefaultMaterial(MD_Surface));
		Instance = UMaterialInstanceDynamic::Create(Parent, this);
		Pool[Slot] = Instance;
	}
	Instance->SetVectorParameterValue(ColorParameter, BaseColor);
	return Instance;
}
