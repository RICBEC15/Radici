#pragma once

#include "CoreMinimal.h"
#include "Components/PoseableMeshComponent.h"

#include "RadiciPuppet.h"

#include "RadiciFigure.generated.h"

/** A person or an animal of the first era: a model with a skeleton, moved by its puppet. */
UCLASS()
class URadiciFigure : public UPoseableMeshComponent
{
	GENERATED_BODY()

public:
	/** Takes the shape of a model of Content/Era1/Creatures. False when it is missing. */
	bool Become(const FString& Creature, bool bAnimal);
	/** Moves the skeleton by one frame. */
	void Live(float DeltaSeconds);
	/** The middle of a hand, in the figure's own space. 0 = left, 1 = right. */
	FVector Palm(int32 Side) const;

	FRadiciPuppet Puppet;

private:
	TArray<FTransform> RestPose;  // of each bone, in the figure's space
	TArray<int32> Limbs;          // which joint of the puppet each bone is
};
