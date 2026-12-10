// CopyRight © Dead Air Game. All Rights Reserved.


#include "DebugGUIGameInstanceSubsystem.h"

void UDebugGUIGameInstanceSubsystem::XToggleDebugGUI()
{
	if (GEngine)
	{
		GEngine->Exec(GetWorld(), TEXT("ImGui.ToggleInput"));
	}
}

