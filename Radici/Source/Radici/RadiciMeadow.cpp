#include "RadiciMeadow.h"

#include "RadiciArt.h"
#include "RadiciLand.h"

#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/Actor.h"

namespace
{
	constexpr double SquareSize = 800.0;
	constexpr double NearReach = 2600.0, FarReach = 11000.0, WindReach = 5000.0;  // cm
	constexpr int32 PerFrame = 6;
}

void URadiciMeadow::Plant(const FRadiciLand& Land, int32 InSeed)
{
	Ground = &Land;
	Seed = InSeed;
	for (const TPair<FIntPoint, FGrown>& Each : Grown)
	{
		Squares[Each.Value.Square]->ClearInstances();
		Free.Add(Each.Value.Square);
	}
	Grown.Reset();
	Last = FVector(UE_DOUBLE_BIG_NUMBER);
}

void URadiciMeadow::Grow(UInstancedStaticMeshComponent* Square, const FIntPoint& Where, bool bNear)
{
	FRandomStream Random(static_cast<int32>(HashCombineFast(GetTypeHash(Where), static_cast<uint32>(Seed))));
	static const TCHAR* const Near[] = {TEXT("GrassNear1"), TEXT("GrassNear2"), TEXT("GrassNear3")};
	static const TCHAR* const Far[] = {TEXT("GrassFar1"), TEXT("GrassFar2")};
	Square->ClearInstances();
	Square->SetStaticMesh(RadiciArt::Model(bNear ? Near[Random.RandHelper(3)] : Far[Random.RandHelper(2)]));
	const int32 Across = bNear ? 11 : 6;
	const double Step = SquareSize / Across;
	TArray<FTransform> Tufts;
	Tufts.Reserve(Across * Across);
	for (int32 Index = 0; Index < Across * Across; ++Index)
	{
		const double X = Where.X * SquareSize + (Index % Across + Random.FRandRange(0.0, 1.0)) * Step;
		const double Y = Where.Y * SquareSize + (Index / Across + Random.FRandRange(0.0, 1.0)) * Step;
		const double Yaw = Random.FRandRange(0.0, 360.0), Size = Random.FRandRange(0.75, 1.2), Chance = Random.FRandRange(0.0, 1.0);
		const double Grass = Ground->GrassAt(X, Y);
		if (Chance < Grass)
		{
			// Lower where it is thin, and in waves over the plain.
			const double Tall = Size * (0.55 + 0.45 * Grass) * (0.82 + 0.5 * FMath::PerlinNoise2D(FVector2D(X, Y) / 1700.0));
			Tufts.Add(FTransform(FRotator(0.0, Yaw, 0.0), FVector(X, Y, Ground->HeightAt(X, Y) - 2.0), FVector(Size, Size, Tall)));
		}
	}
	Square->AddInstances(Tufts, false, false, false);
}

void URadiciMeadow::Follow(const FVector& Eye)
{
	if (!Ground)
	{
		return;
	}
	const double Moved = FVector::DistXY(Eye, Last);
	Last = Eye;
	const FIntPoint Here(FMath::FloorToInt32(Eye.X / SquareSize), FMath::FloorToInt32(Eye.Y / SquareSize));
	const auto AwayFrom = [&Eye](const FIntPoint& Where)
	{
		return FVector2D::Distance(FVector2D(Eye), (FVector2D(Where) + FVector2D(0.5, 0.5)) * SquareSize);
	};
	for (auto Each = Grown.CreateIterator(); Each; ++Each)
	{
		if (AwayFrom(Each->Key) > FarReach + SquareSize)
		{
			Squares[Each->Value.Square]->ClearInstances();
			Free.Add(Each->Value.Square);
			Each.RemoveCurrent();
		}
	}
	// The faster it goes, the more squares change; after a jump, all of them.
	int32 Left = Moved > 1500.0 ? MAX_int32 : PerFrame + FMath::CeilToInt32(Moved / 12.0);
	const int32 Reach = FMath::CeilToInt32(FarReach / SquareSize);
	// From the feet outwards, so what is missing for a moment is far away.
	for (int32 Ring = 0; Ring <= Reach && Left > 0; ++Ring)
	{
		for (int32 Y = -Ring; Y <= Ring && Left > 0; ++Y)
		{
			for (int32 X = -Ring; X <= Ring && Left > 0; X += FMath::Abs(Y) == Ring ? 1 : FMath::Max(2 * Ring, 1))
			{
				const FIntPoint Where = Here + FIntPoint(X, Y);
				const double Away = AwayFrom(Where);
				if (Away > FarReach)
				{
					continue;
				}
				FGrown* Known = Grown.Find(Where);
				// A little slack, so a square on the border does not change back and forth.
				const bool bNear = Away < NearReach + (Known && Known->bNear ? 300.0 : 0.0);
				if (Known && Known->bNear == bNear)
				{
					continue;
				}
				if (!Known)
				{
					FGrown Fresh;
					if (Free.IsEmpty())
					{
						UInstancedStaticMeshComponent* Square = NewObject<UInstancedStaticMeshComponent>(GetOwner());
						Square->SetupAttachment(this);
						Square->SetCollisionEnabled(ECollisionEnabled::NoCollision);
						Square->SetCastShadow(false);
						// Thousands of blades: they are lit, but too thin to light or to darken what is around them.
						Square->SetAffectDynamicIndirectLighting(false);
						Square->SetAffectDistanceFieldLighting(false);
						Square->SetVisibleInRayTracing(false);
						Square->SetWorldPositionOffsetDisableDistance(static_cast<int32>(WindReach));
						Square->RegisterComponent();
						Free.Add(Squares.Add(Square));
					}
					Fresh.Square = Free.Pop();
					Known = &Grown.Add(Where, Fresh);
				}
				Known->bNear = bNear;
				Grow(Squares[Known->Square], Where, bNear);
				--Left;
			}
		}
	}
}
