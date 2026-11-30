// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Inventory/DA_InventoryItemDefinition.h"
#include "DA_InventoryItemFragment_Equipable.generated.h"

/**
 * 
 */
UCLASS()
class DEADAIR_API UDA_InventoryItemFragment_Equipable : public UDA_InventoryItemFragment
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<class UDA_EquipmentDefinition> EquipmentDefinition;
};
