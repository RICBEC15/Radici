#pragma once

#include "CoreMinimal.h"

#include "radici/character/body.hpp"

class UMaterialInterface;
class UProceduralMeshComponent;

/** Lets the character core spread its work over Unreal's worker threads. */
radici::character::ParallelFor RadiciMakeParallelFor();

/** Puts a body made by the character core into a mesh component. Returns the number of triangles. */
int32 RadiciFillBodyMesh(UProceduralMeshComponent& Target, const radici::character::BodyMesh& Built,
	TFunctionRef<UMaterialInterface*(int32 Surface, const FLinearColor& SurfaceColor)> MaterialFor);
