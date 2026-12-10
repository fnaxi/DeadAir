// CopyRight © Dead Air Game. All Rights Reserved.


#include "DA_EquipmentComponent.h"

// Sets default values for this component's properties
UDA_EquipmentComponent::UDA_EquipmentComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;
}

UDA_InventoryItem* UDA_EquipmentComponent::EquipItem(FGameplayTag Slot, UDA_InventoryItem* NewItem)
{
	//@TODO: equipment component

	// Equipment.Add()
	
	//@TODO: swap item
	return nullptr;
}

void UDA_EquipmentComponent::UnequipItem(FGameplayTag Slot)
{
}

class UDA_InventoryItem* UDA_EquipmentComponent::GetItem(const FGameplayTag InTag)
{
	TObjectPtr<UDA_InventoryItem>* Item = Equipment.Find(InTag);
	return Item ? *Item : nullptr;
}

// Called when the game starts
void UDA_EquipmentComponent::BeginPlay()
{
	Super::BeginPlay();
}

