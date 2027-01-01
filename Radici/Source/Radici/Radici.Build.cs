using System.IO;
using UnrealBuildTool;

public class Radici : ModuleRules
{
	public Radici(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore" });
		PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore", "ProceduralMeshComponent", "RHI" });

		// The engine-independent character core lives in character/ at the repository root, with its
		// own tests. The CharacterCore*.cpp files compile its sources into this module.
		string RepositoryRoot = Path.GetFullPath(Path.Combine(ModuleDirectory, "..", "..", ".."));
		PrivateIncludePaths.Add(Path.Combine(RepositoryRoot, "character", "include"));
		// The simulation core in sim/ comes in the same way, through the SimCore*.cpp files.
		PrivateIncludePaths.Add(Path.Combine(RepositoryRoot, "sim", "include"));

		// Each core source must stay its own translation unit: a unity build would merge their
		// file-local helpers.
		bUseUnity = false;
	}
}
