// CopyRight © Dead Air Game. All Rights Reserved.


#include "DA_GameInstance.h"

#include "Framework/Application/NavigationConfig.h"

void UDA_GameInstance::Init()
{
	Super::Init();

	TSharedRef<FNavigationConfig> NavigationConfig = FSlateApplication::Get().GetNavigationConfig();
	NavigationConfig->bTabNavigation = false;
	// NavigationConfig->bKeyNavigation = false;
	// NavigationConfig->bAnalogNavigation = false;
}

