// CopyRight © Dead Air Game. All Rights Reserved.


#include "DeadAirModule.h"

#include "DevWatermark.h"
#include "Modules/ModuleManager.h"

void FDeadAirModule::StartupModule()
{
	if (FDevWatermarkModule* WatermarkModule = FModuleManager::Get().LoadModulePtr<FDevWatermarkModule>(TEXT("DevWatermark")))
	{
		WatermarkModule->SetBuildName(BUILD_NAME);
	}
}

void FDeadAirModule::ShutdownModule()
{
}

IMPLEMENT_PRIMARY_GAME_MODULE( FDeadAirModule, DeadAir, "DeadAir" );

