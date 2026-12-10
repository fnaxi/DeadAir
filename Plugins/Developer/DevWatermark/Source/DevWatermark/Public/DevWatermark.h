// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

DECLARE_LOG_CATEGORY_EXTERN(LogDevWatermark, Log, All)

class FDevWatermarkModule : public IModuleInterface
{
public:
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;

	/**
	 * This is what you actually need to call in your game's module startup method to change BuildName text block. For @example
	 *
	 *	void FMyGameModule::StartupModule()
	 *	{
	 *		if (FDevWatermarkModule* WatermarkModule = FModuleManager::Get().LoadModulePtr<FDevWatermarkModule>(TEXT("DevWatermark")))
	 *		{
	 *			WatermarkModule->SetBuildName( BUILD_NAME );
	 *		}
	 *	}
	 *
	 * @param InBuildName	The name of the build that will be shown to the user.
	 *						Commonly the name should've been pre-defined in your MyGame.Build.cs like in this @example
	 *
	 *	public class MyGame : ModuleRules
	 *	{
	 *		public MyGame(ReadOnlyTargetRules Target) : base(Target)
	 *		{
	 *			string Date = DateTime.UtcNow.Date.ToString("yyyyMMdd");
	 *			PublicDefinitions.Add($"BUILD_NAME=TEXT(\"dev_build_{Date}\")");
	 *		}
	 *	}
	 */
	void DEVWATERMARK_API SetBuildName(const FString& InBuildName);
	
	FORCEINLINE const FString& GetBuildName() const { return BuildName; }

private:
	void CreateDevWatermark();

	TSharedPtr<SWidget> DevNoticeWidget;
	FDelegateHandle OnViewportCreated;

	FString BuildName = TEXT("Check FDevWatermarkModule::SetBuildName() method in DevWatermark.h!");
};
