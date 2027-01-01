using UnrealBuildTool;

public class RadiciEditorTarget : TargetRules
{
	public RadiciEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("Radici");
	}
}
