// CopyRight © Dead Air Game. All Rights Reserved.


#include "DA_CheatManager.h"

#include "DA_MiscUtils.h"
#include "Inventory/DA_InventoryComponent.h"
#include "Inventory/DA_InventoryItem.h"
#include "Player/DA_Character.h"

void UDA_CheatManager::XAddInventoryItem(const FName& ItemName)
{
	if (const ADA_Character* Character = Cast<ADA_Character>(GetOuterAPlayerController()->GetPawn()))
	{
		if (UDA_InventoryComponent* InventoryComponent = Character->GetComponentByClass<UDA_InventoryComponent>())
		{
			InventoryComponent->AddNewItemByName(ItemName);
		}
	}
}

void UDA_CheatManager::XForceInventoryUpdate()
{
	if (const ADA_Character* Character = Cast<ADA_Character>(GetOuterAPlayerController()->GetPawn()))
	{
		if (UDA_InventoryComponent* InventoryComponent = Character->GetComponentByClass<UDA_InventoryComponent>())
		{
			InventoryComponent->NotifyInventoryUpdated();
		}
	}
}

void UDA_CheatManager::XPrintInventoryContent()
{
	if (const ADA_Character* Character = Cast<ADA_Character>(GetOuterAPlayerController()->GetPawn()))
	{
		if (UDA_InventoryComponent* InventoryComponent = Character->GetComponentByClass<UDA_InventoryComponent>())
		{
			for (UDA_InventoryItem* Item : InventoryComponent->GetItems())
			{
				DEBUG_MESSAGE(10.0f, FColor::Yellow, *Item->GetName())
			}
		}
	}
}
