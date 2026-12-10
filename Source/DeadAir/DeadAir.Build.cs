// CopyRight © Dead Air Game. All Rights Reserved.

using System;
using EpicGames.Core;
using UnrealBuildTool;

public class DeadAir : ModuleRules
{
	public DeadAir(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		
		PublicDependencyModuleNames.AddRange(
		[
			// Game
			// ...
			
			// Plugins
			"CommonGame",
			// "GameplayMessageRouter",
			"DevWatermark",
			
			// Engine
			"Core",
			"CoreUObject",
			
			"Engine",
			
			"InputCore",
			"EnhancedInput",
			
			"GameplayAbilities",
			"GameplayTags",
			"GameplayTasks",
			
			"HeadMountedDisplay",
			"UMG",
			"CommonUI"
		]);
		
		PrivateDependencyModuleNames.AddRange(
		[
			// ...
		]);

		// Uncomment if you are using Slate UI
		PrivateDependencyModuleNames.AddRange(["Slate", "SlateCore"]);
		
		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");
		
		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
		
		PublicIncludePaths.Add("DeadAir");

		const string BuildType = "development";
		
		int BuildNumber = GenerateBuildNumber(DateTime.UtcNow.Date, DevelopmentStartDate);
		PublicDefinitions.Add($"BUILD_NAME=TEXT(\"{BuildType}_build_{BuildNumber}\")");

		SetupGameplayDebuggerSupport(Target);
	}
	
	public static int GenerateBuildNumber(DateTime CurrentDate, DateTime StartDate)
	{
		DateTime Date = CurrentDate.Date;
		DateTime Start = StartDate.Date;
		
		if (Date < Start) return 1000;

		int YearIndex = 1;
		DateTime YearStart = Start;
		DateTime NextYearStart = Start.AddYears(1);

		while (Date >= NextYearStart)
		{
			YearIndex++;
			YearStart = NextYearStart;
			NextYearStart = Start.AddYears(YearIndex);
		}

		int DaysInDevYear = (NextYearStart - YearStart).Days;
		int DayOffset = (Date - YearStart).Days;

		// spread 0..(days_in_dev_year - 1) across 0..999
		int Days = (int) Math.Floor((double)DayOffset * 1000.0 / DaysInDevYear);
		Days = Math.Clamp(Days, 0, 999);

		return (YearIndex * 1000) + Days;
	}
	
	private static readonly DateTime DevelopmentStartDate = new(2025, 7, 13, 0, 0, 0, DateTimeKind.Utc); // 2025, July 13
}
