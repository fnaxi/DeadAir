// CopyRight © Dead Air Game. All Rights Reserved.


#include "DeadAirModule.h"

#include "DevWatermark.h"
#include "Modules/ModuleManager.h"

#if WITH_GAMEPLAY_DEBUGGER
	#include "GameplayDebugger.h"
	#include "Debug/DA_GameplayDebuggerCategory_Inventory.h"
#endif

void FDeadAirModule::StartupModule()
{
	if (FDevWatermarkModule* WatermarkModule = FModuleManager::Get().LoadModulePtr<FDevWatermarkModule>(TEXT("DevWatermark")))
	{
		WatermarkModule->SetBuildName( BUILD_NAME );
	}

#if WITH_GAMEPLAY_DEBUGGER
	IGameplayDebugger& GameplayDebugger = IGameplayDebugger::Get();
	GameplayDebugger.RegisterCategory(
		TEXT("Inventory"),
		IGameplayDebugger::FOnGetCategory::CreateStatic(&FDA_GameplayDebuggerCategory_Inventory::MakeInstance),
		EGameplayDebuggerCategoryState::EnabledInGameAndSimulate
	);
	
	GameplayDebugger.NotifyCategoriesChanged();
#endif
}

void FDeadAirModule::ShutdownModule()
{
#if WITH_GAMEPLAY_DEBUGGER
	if (IGameplayDebugger::IsAvailable())
	{
		IGameplayDebugger::Get().UnregisterCategory(TEXT("Inventory"));
	}
#endif
}

IMPLEMENT_PRIMARY_GAME_MODULE( FDeadAirModule, DeadAir, "DeadAir" );

