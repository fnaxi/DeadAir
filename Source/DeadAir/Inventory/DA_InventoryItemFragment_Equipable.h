// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "DA_InventoryItemDefinition.h"
#include "DA_InventoryItemFragment_Equipable.generated.h"

enum class EDA_EquipmentSlot : uint8;

/**
 * 
 */
UCLASS()
class DEADAIR_API UDA_InventoryItemFragment_Equipable : public UDA_InventoryItemFragment
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly)
	EDA_EquipmentSlot Slot;

	// @TODO: Revisit this
	// TObjectPtr<class UDA_EquipmentDefinition> EquipmentDefinition;
};
