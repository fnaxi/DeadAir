// CopyRight © Dead Air Game. All Rights Reserved.


#include "DeadAirEditor.h"

void FDeadAirEditorModule::StartupModule()
{
	FPropertyEditorModule& PropertyModule = FModuleManager::LoadModuleChecked<FPropertyEditorModule>("PropertyEditor");

	const TSharedRef<FPropertySection> GameplaySection = PropertyModule.FindOrCreateSection(TEXT("Actor"), TEXT("Gameplay"), NSLOCTEXT("PropertySection", "Gameplay", "Gameplay"));
	GameplaySection->AddCategory(TEXT("Gameplay"));
	
	PropertyModule.NotifyCustomizationModuleChanged();
}

void FDeadAirEditorModule::ShutdownModule()
{
}

IMPLEMENT_MODULE(FDeadAirEditorModule, DeadAirEditor)

