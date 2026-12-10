// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "DebugGUIGameInstanceSubsystem.generated.h"

/**
 * 
 */
UCLASS()
class DEBUGGUI_API UDebugGUIGameInstanceSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UFUNCTION(Exec)
	void XToggleDebugGUI();
};
