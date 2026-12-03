// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "DebugTabBase.h"
#include "SpawnDebugTab.generated.h"

/**
 * 
 */
UCLASS()
class DEBUGGUI_API USpawnDebugTab : public UDebugTabBase
{
	GENERATED_BODY()

public:
	USpawnDebugTab();
	
	virtual void OnInitialize() override;
	virtual void OnDraw() override;
	virtual void OnTick() override;

private:
	UPROPERTY()
	TWeakObjectPtr<class UDA_InventoryComponent> Inventory;
	
	TArray<FAssetData> ItemDefinitionAssets;
};
