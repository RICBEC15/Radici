#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"

#include "RadiciMeadow.generated.h"

class FRadiciLand;
class UInstancedStaticMeshComponent;

/** The grass around the camera: tall and thick nearby, simple tufts further off, nothing where it can't be seen. */
UCLASS()
class URadiciMeadow : public USceneComponent
{
	GENERATED_BODY()

public:
	/** Starts again on this land, which must outlive the meadow. */
	void Plant(const FRadiciLand& Land, int32 Seed);
	/** Call every frame. A few squares change at a time, all of them after a jump. */
	void Follow(const FVector& Eye);

private:
	void Grow(UInstancedStaticMeshComponent* Square, const FIntPoint& Where, bool bNear);

	// Two for each square of ground: the meadow reuses them as the camera moves on.
	UPROPERTY()
	TArray<TObjectPtr<UInstancedStaticMeshComponent>> Squares;
	TArray<int32> Free;

	struct FGrown
	{
		int32 Square = INDEX_NONE;
		bool bNear = false;
	};
	TMap<FIntPoint, FGrown> Grown;
	const FRadiciLand* Ground = nullptr;
	int32 Seed = 0;
	FVector Last = FVector(UE_DOUBLE_BIG_NUMBER);
};
