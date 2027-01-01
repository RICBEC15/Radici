#pragma once

#include "CoreMinimal.h"

class UMaterialInterface;
class USkeletalMesh;
class USoundBase;
class UStaticMesh;

/**
 * The models, materials and sounds of the first era, in Content/Era1. They are made by the scripts in
 * tools/art. One that is missing is reported once and comes back empty: the mission goes on without it.
 */
namespace RadiciArt
{
	UStaticMesh* Model(const FString& Name);
	USkeletalMesh* Creature(const FString& Name);
	UMaterialInterface* Material(const FString& Name);
	USoundBase* Sound(const FString& Name);
}
