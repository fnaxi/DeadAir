// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "DebugTabBase.h"
#include "ToolSettingsDebugTab.generated.h"

/**
 * 
 */
UCLASS()
class DEBUGGUI_API UToolSettingsDebugTab : public UDebugTabBase
{
	GENERATED_BODY()

public:
	UToolSettingsDebugTab();
	
	virtual void OnInitialize() override;
	virtual void OnDraw() override;
	virtual void OnTick() override;

private:
	float Transparency = 1.0f;
};
