// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "DA_EquipmentDefinition.generated.h"

/**
 * 
 */
UENUM()
enum class EDA_EquipmentSlot : uint8
{
	PrimaryWeapon,
	SecondaryWeapon,
	Pistol,
	Knife,

	Mask,
	Outfit,
	Backpack
};

/**
 * 
 */
UCLASS(BlueprintType)
class DEADAIR_API UDA_EquipmentDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly)
	EDA_EquipmentSlot Slot;
	
	//@TODO: Revisit this
};
