#include "RadiciBodyMesh.h"

#include "Async/ParallelFor.h"
#include "Materials/MaterialInterface.h"
#include "ProceduralMeshComponent.h"

#include <functional>

radici::character::ParallelFor RadiciMakeParallelFor()
{
	return [](int ItemCount, const std::function<void(int)>& Work)
	{
		ParallelFor(ItemCount, [&Work](int32 Item) { Work(Item); }, EParallelForFlags::Unbalanced);
	};
}

int32 RadiciFillBodyMesh(UProceduralMeshComponent& Target, const radici::character::BodyMesh& Built,
	TFunctionRef<UMaterialInterface*(int32 Surface, const FLinearColor& SurfaceColor)> MaterialFor)
{
	const TArray<FVector2D> NoUVs;
	const TArray<FLinearColor> NoColors;
	const TArray<FProcMeshTangent> NoTangents;
	TArray<FVector> Positions;
	TArray<FVector> Normals;
	TArray<int32> Triangles;
	int32 TriangleCount = 0;

	Target.ClearAllMeshSections();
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
		// the side that cross product points away from, so swap two corners.
		for (size_t Corner = 0; Corner + 2 < Section.indices.size(); Corner += 3)
		{
			Triangles.Add(static_cast<int32>(Section.indices[Corner]));
			Triangles.Add(static_cast<int32>(Section.indices[Corner + 2]));
			Triangles.Add(static_cast<int32>(Section.indices[Corner + 1]));
		}
		const int32 MeshSectionIndex = static_cast<int32>(SectionIndex);
		Target.CreateMeshSection_LinearColor(MeshSectionIndex, Positions, Triangles, Normals, NoUVs, NoColors, NoTangents, false);
		Target.SetMaterial(MeshSectionIndex, MaterialFor(static_cast<int32>(Section.surface), FLinearColor(Section.color.r, Section.color.g, Section.color.b)));
		TriangleCount += Triangles.Num() / 3;
	}
	return TriangleCount;
}
