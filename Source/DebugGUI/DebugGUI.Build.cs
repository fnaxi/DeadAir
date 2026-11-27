using UnrealBuildTool;

public class DebugGUI : ModuleRules
{
	public DebugGUI(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(
		[
			"Core",
			
			"ImGui"
		]);

		PrivateDependencyModuleNames.AddRange(
		[
			"CoreUObject",
			"Engine",
			"Slate",
			"SlateCore",
			"RHI",
			
			"DeadAir"
		]);
	}
}