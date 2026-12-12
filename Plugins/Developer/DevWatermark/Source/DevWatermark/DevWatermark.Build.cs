// CopyRight Dead Air Game. All Rights Reserved.

using System;
using UnrealBuildTool;

public class DevWatermark : ModuleRules
{
	private bool bUsingSteam = false;
	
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

		if (bUsingSteam)
		{
			PrivateDependencyModuleNames.AddRange(
			[
				"OnlineSubsystem",
				"OnlineSubsystemUtils"
			]);
		}
		PrivateDefinitions.Add($"DEV_WATERMARK_USING_STEAM={ (bUsingSteam ? "1" : "0") }");

		PrivateIncludePathModuleNames.AddRange(
		[
			"Settings"
		]);
	}
}
