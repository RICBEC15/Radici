using System.IO;
using UnrealBuildTool;

public class Radici : ModuleRules
{
	public Radici(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore" });
		PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore", "ProceduralMeshComponent" });

		// The engine-independent character core lives in character/ at the repository root, with its
		// own tests. The CharacterCore*.cpp files compile its sources into this module.
		string RepositoryRoot = Path.GetFullPath(Path.Combine(ModuleDirectory, "..", "..", ".."));
		PrivateIncludePaths.Add(Path.Combine(RepositoryRoot, "character", "include"));

		// Each core source must stay its own translation unit: a unity build would merge their
		// file-local helpers.
		bUseUnity = false;
	}
}
