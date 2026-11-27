// CopyRight Dead Air Game. All Rights Reserved.

using System;
using UnrealBuildTool;

public class DevWatermark : ModuleRules
{
	public DevWatermark(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(
		[
			"Core",
			"CoreUObject",
			"Engine",
			"Slate",
			"SlateCore",
			"UMG",
			"DeveloperSettings"
		]);

		PrivateIncludePathModuleNames.AddRange(
		[
			"Settings"
		]);
		
		//BuildName = "Work in Progress. Subject to change";
	}
}
