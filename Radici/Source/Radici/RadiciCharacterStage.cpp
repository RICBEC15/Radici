#include "RadiciCharacterStage.h"

#include "Radici.h"
#include "RadiciArt.h"
#include "RadiciCharacter.h"
#include "RadiciCharacterEditorState.h"
#include "RadiciPaint.h"

#include "Camera/CameraComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SceneComponent.h"
#include "Components/SkyLightComponent.h"
#include "Engine/GameViewportClient.h"
#include "Engine/TextureCube.h"
#include "Engine/World.h"
#include "HAL/PlatformTime.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "ProceduralMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	// While a slider moves: all the fur, or the bare hide shows between the tufts. The hair starts on a spiral, and one lock
	// in five or more of it would stand in rows, with skin between them.
	constexpr FRadiciDetail Draft = {1.2f, 0.60f, 4, 1};
	constexpr FRadiciDetail Fine = {0.6f, 0.22f, 1, 1};  // once it rests
	constexpr double RestSeconds = 0.3;         // how long a slider must rest before the fine one
	constexpr float CameraFieldOfView = 32.0f;  // horizontal, in degrees
	constexpr double StudioRadius = 1200.0;     // cm, from the character to the wall
	constexpr double FloorHeight = -0.1;        // just under the soles
	constexpr float Exposure = 1.7f;            // for these lights, whatever is on the stage
}

/** A character being made on other threads, with all it takes. */
struct FRadiciMaking
{
	TSharedPtr<FRadiciCharacterEditorState> State;  // for its table, which never changes
	radici::character::Preset Preset;
	uint32 Revision = 0;
	bool bDraft = false;
	std::atomic<bool> bGiveUp{false};

	FRadiciCharacter Figure;
	bool bMade = false;
	double Milliseconds = 0.0;
};

ARadiciCharacterStage::ARadiciCharacterStage()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SceneRoot->SetMobility(EComponentMobility::Movable);
	SetRootComponent(SceneRoot);

	Ground = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Ground"));
	Ground->SetupAttachment(SceneRoot);
	Ground->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	// The wall is only there to be seen: light comes in through it.
	Backdrop = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("Backdrop"));
	Backdrop->SetupAttachment(SceneRoot);
	Backdrop->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Backdrop->SetCastShadow(false);
	Backdrop->bAffectDynamicIndirectLighting = false;
	Backdrop->bAffectDistanceFieldLighting = false;
	Backdrop->bVisibleInRayTracing = false;
	Backdrop->SetLightingChannels(false, true, false);  // only the sky reaches it, so it looks as it is painted

	Turntable = CreateDefaultSubobject<USceneComponent>(TEXT("Turntable"));
	Turntable->SetupAttachment(SceneRoot);

	BodyMesh = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("BodyMesh"));
	BodyMesh->SetupAttachment(Turntable);
	BodyMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	HeadMesh = CreateDefaultSubobject<UProceduralMeshComponent>(TEXT("HeadMesh"));
	HeadMesh->SetupAttachment(BodyMesh);
	HeadMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SceneRoot);
	Camera->SetFieldOfView(CameraFieldOfView);
	Camera->PostProcessSettings.bOverride_MotionBlurAmount = true;
	Camera->PostProcessSettings.MotionBlurAmount = 0.0f;
	// Fixed, or pale skin would make the whole studio darker and dark skin brighter.
	Camera->PostProcessSettings.bOverride_AutoExposureMinBrightness = true;
	Camera->PostProcessSettings.bOverride_AutoExposureMaxBrightness = true;
	Camera->PostProcessSettings.AutoExposureMinBrightness = Exposure;
	Camera->PostProcessSettings.AutoExposureMaxBrightness = Exposure;

	// A warm sun from the camera's left, a cool sky all around, a weak light from the other side so that no cheek is
	// lost in the dark, and a rim from behind. The camera looks along -X, so +Y is on the left of the screen.
	KeyLight = MakeLight(TEXT("KeyLight"), FRotator(-38.0, -141.0, 0.0), 6.5f, FLinearColor(1.0f, 0.94f, 0.86f), true);
	KeyLight->SetForwardShadingPriority(1);  // the one light that counts where only one can
	KeyLight->SetLightSourceAngle(4.0f);
	FillLight = MakeLight(TEXT("FillLight"), FRotator(-14.0, 135.0, 0.0), 0.4f, FLinearColor(0.86f, 0.91f, 1.0f), false);
	RimLight = MakeLight(TEXT("RimLight"), FRotator(-36.0, 32.0, 0.0), 5.0f, FLinearColor(0.95f, 0.97f, 1.0f), true);
	RimLight->SetSpecularScale(0.2f);  // or it turns hair white
	SkyLight = CreateDefaultSubobject<USkyLightComponent>(TEXT("SkyLight"));
	SkyLight->SetupAttachment(SceneRoot);
	SkyLight->SetMobility(EComponentMobility::Movable);
	static ConstructorHelpers::FObjectFinder<UTextureCube> Even(TEXT("/Engine/EngineResources/GrayLightTextureCube.GrayLightTextureCube"));
	SkyLight->SourceType = ESkyLightSourceType::SLS_SpecifiedCubemap;
	SkyLight->Cubemap = Even.Object;
	SkyLight->SetLightColor(FLinearColor(0.84f, 0.92f, 1.0f));
	SkyLight->SetIntensity(1.6f);
	// What the sunlit earth throws back. Without it, where Lumen is off, all that looks down is black: lids, nose, chin.
	SkyLight->SetLowerHemisphereColor(FLinearColor(0.24f, 0.19f, 0.14f));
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
}

bool ARadiciCharacterStage::IsAtRest() const
{
	return EditorState.IsValid() && Shown.IsValid() && !Making.IsValid() && Shown->Revision == EditorState->GetRevision() && !Shown->bDraft;
}

void ARadiciCharacterStage::BeginPlay()
{
	Super::BeginPlay();
	BuildBackdrop();
}

void ARadiciCharacterStage::EndPlay(const EEndPlayReason::Type Reason)
{
	if (Making.IsValid())
	{
		Making->bGiveUp = true;
		MakingTask.Wait();
		Making.Reset();
	}
	Super::EndPlay(Reason);
}

void ARadiciCharacterStage::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!EditorState.IsValid() || !EditorState->IsLoaded())
	{
		return;
	}

	KeepUp();
	if (Shown.IsValid())
	{
		FRadiciPuppet& Puppet = Shown->Figure.Puppet;
		Puppet.Update(DeltaSeconds);
		Shown->Figure.Show(*BodyMesh, *HeadMesh);
		HeadMoved = FMath::VInterpTo(HeadMoved, Puppet.Move(ERadiciBone::Head).TransformPosition(HeadCenter) - HeadCenter, DeltaSeconds, 1.5f);
	}
	Turntable->SetRelativeRotation(FRotator(0.0, EditorState->GetModelYaw(), 0.0));
	UpdateCamera(DeltaSeconds);
}

void ARadiciCharacterStage::BuildBackdrop()
{
	constexpr int32 Segments = 96;
	const FVector Center(0.0, 0.0, FloorHeight);
	// Rings of points, each with one point more than it needs, drawn from the side their normals look to.
	const auto Spread = [&Center](UProceduralMeshComponent& Target, int32 Rings, TFunctionRef<void(double Part, const FVector& Way, FVector& Point, FVector& Normal, FLinearColor& Color)> Place)
	{
		TArray<FVector> Points, Normals;
		TArray<FVector2D> UVs;
		TArray<FLinearColor> Colors;
		TArray<FProcMeshTangent> Tangents;
		TArray<int32> Triangles;
		for (int32 Ring = 0; Ring <= Rings; ++Ring)
		{
			for (int32 Segment = 0; Segment <= Segments; ++Segment)
			{
				const double Angle = UE_DOUBLE_TWO_PI * Segment / Segments;
				FVector Point, Normal;
				FLinearColor Color;
				Place(Ring / static_cast<double>(Rings), FVector(FMath::Cos(Angle), FMath::Sin(Angle), 0.0), Point, Normal, Color);
				Points.Add(Center + Point);
				Normals.Add(Normal);
				UVs.Add(FVector2D(Point.X, Point.Y) / 150.0);
				Color.A = 0.0f;
				Colors.Add(Color);
				Tangents.Add(FProcMeshTangent(FVector::XAxisVector, false));
			}
		}
		constexpr int32 Row = Segments + 1;
		for (int32 Corner = 0; Corner < Rings * Row; ++Corner)
		{
			if (Corner % Row < Segments)
			{
				Triangles.Append({Corner, Corner + 1, Corner + Row, Corner + 1, Corner + Row + 1, Corner + Row});
			}
		}
		Target.CreateMeshSection_LinearColor(0, Points, Triangles, Normals, UVs, Colors, Tangents, false, false);
	};
	// The grain of earth, without its shine.
	const auto Dull = [this](float Detail)
	{
		UMaterialInterface* Earth = RadiciArt::Material(TEXT("MI_Earth"));
		UMaterialInstanceDynamic* Look = Earth ? UMaterialInstanceDynamic::Create(Earth, this) : nullptr;
		if (Look)
		{
			Look->SetScalarParameterValue(TEXT("DetailAmount"), Detail);
			Look->SetScalarParameterValue(TEXT("NormalAmount"), Detail);
			Look->SetScalarParameterValue(TEXT("RoughnessAdd"), 1.0f);
			Look->SetScalarParameterValue(TEXT("Specular"), 0.0f);
		}
		return Look;
	};

	// The ground: earth, lost in the dark away from the character.
	Spread(*Ground, 28, [](double Part, const FVector& Way, FVector& Point, FVector& Normal, FLinearColor& Color)
	{
		Point = Way * StudioRadius * Part * Part;
		Normal = FVector::UpVector;
		Color = RadiciPaint::Coded(FMath::Lerp(FLinearColor(0.125f, 0.094f, 0.068f), FLinearColor(0.0125f, 0.0110f, 0.0098f), static_cast<float>(FMath::SmoothStep(80.0, 700.0, Point.Size()))));
	});
	Ground->SetMaterial(0, Dull(1.0f));

	// The wall: a half sphere seen from inside. It rises from the ground as dark as that, with some light on it behind the character.
	Spread(*Backdrop, 32, [](double Part, const FVector& Way, FVector& Point, FVector& Normal, FLinearColor& Color)
	{
		const double Up = 0.5 * UE_DOUBLE_PI * Part;
		const FVector Out = Way * FMath::Cos(Up) + FVector(0.0, 0.0, FMath::Sin(Up));
		Point = Out * StudioRadius;
		Normal = FMath::Lerp(FVector::UpVector, -Out, FMath::SmoothStep(0.0, 0.24, Up)).GetSafeNormal();
		const double Off = FMath::Acos(FMath::Clamp(FVector::DotProduct(Out, FVector(-0.985, 0.0, 0.174)), -1.0, 1.0));
		const double Lit = FMath::Exp(-FMath::Square(Off / 0.42)) * FMath::SmoothStep(-0.05, 0.22, Up);
		Color = RadiciPaint::Coded(FMath::Lerp(FLinearColor(0.115f, 0.104f, 0.094f), FLinearColor(0.46f, 0.41f, 0.36f), static_cast<float>(Lit)));
	});
	Backdrop->SetMaterial(0, Dull(0.0f));
}

void ARadiciCharacterStage::KeepUp()
{
	if (Making.IsValid() && MakingTask.IsCompleted())
	{
		if (Making->bMade)
		{
			Present(Making.ToSharedRef());
		}
		Making.Reset();
	}
	const uint32 Wanted = EditorState->GetRevision();
	if (Making.IsValid())
	{
		// The fine one of something that has changed meanwhile is not worth waiting for.
		Making->bGiveUp = Making->bGiveUp || (!Making->bDraft && Making->Revision != Wanted);
		return;
	}
	const bool bResting = !EditorState->WasLastChangeContinuous() || FPlatformTime::Seconds() - EditorState->GetLastChangeTime() > RestSeconds;
	const bool bCurrent = Shown.IsValid() && Shown->Revision == Wanted;
	if (bCurrent && (!Shown->bDraft || !bResting))
	{
		return;
	}
	Making = MakeShared<FRadiciMaking>();
	Making->State = EditorState;
	Making->Preset = EditorState->CurrentPreset();
	Making->Revision = Wanted;
	Making->bDraft = !bCurrent && !bResting;
	MakingTask = UE::Tasks::Launch(TEXT("Radici.Character"), [Work = Making]()
	{
		const double Start = FPlatformTime::Seconds();
		Work->bMade = Work->Figure.Make(Work->State->Table(), Work->Preset, Work->bDraft ? Draft : Fine, &Work->bGiveUp);
		Work->Milliseconds = 1000.0 * (FPlatformTime::Seconds() - Start);
	});
}

void ARadiciCharacterStage::Present(const TSharedRef<FRadiciMaking>& Made)
{
	const double Start = FPlatformTime::Seconds();
	FRadiciCharacter& Figure = Made->Figure;
	if (Shown.IsValid())
	{
		Figure.Puppet.Continue(Shown->Figure.Puppet);
	}
	else
	{
		Figure.Puppet.Snap();
		Figure.Puppet.Update(0.0f);
	}
	Figure.Fill(*BodyMesh, *HeadMesh);

	const radici::character::Layout& Layout = Figure.GetLayout();
	HeadCenter = FVector(Layout.head_center.x, Layout.head_center.y, Layout.head_center.z);
	FigureHeight = FMath::Max(Layout.height, 100.0f);
	HeadHeight = FMath::Max(Layout.head_height, 15.0f);
	if (!Shown.IsValid())
	{
		HeadMoved = Figure.Puppet.Move(ERadiciBone::Head).TransformPosition(HeadCenter) - HeadCenter;
	}
	Shown = Made;
	++Builds;
	UE_LOG(LogRadici, Verbose, TEXT("%s character: %d triangles in %.0f ms, and %.0f ms to show them"), Made->bDraft ? TEXT("Draft") : TEXT("Fine"), Figure.CountTriangles(), Made->Milliseconds, 1000.0 * (FPlatformTime::Seconds() - Start));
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

	const FVector BodyAim = GetActorLocation() + FVector(0.0, 0.0, static_cast<double>(FigureHeight) * 0.5);
	const FVector FaceAim = Turntable->GetComponentTransform().TransformPosition(HeadCenter + HeadMoved);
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
