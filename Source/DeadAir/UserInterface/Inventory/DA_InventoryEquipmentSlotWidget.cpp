// CopyRight © Dead Air Game. All Rights Reserved.


#include "DA_InventoryEquipmentSlotWidget.h"

#include "DA_InventoryDraggedItemWidget.h"
#include "DA_InventoryItem_DragDropOperation.h"
#include "DA_LogChannels.h"
#include "Components/Image.h"
#include "Equipment/DA_EquipmentDefinition.h"
#include "Inventory/DA_InventoryComponent.h"
#include "Inventory/DA_InventoryItem.h"
#include "Inventory/DA_InventoryItemFragment_Equipable.h"
#include "UserInterface/DA_UIManagerSubsystem.h"

void UDA_InventoryEquipmentSlotWidget::UpdateSlot(UDA_InventoryItem* InItem)
{
	Item = InItem;
	
	if (UGameInstance* GameInstance = GetGameInstance())
	{
		if (UDA_UIManagerSubsystem* UIManager = GameInstance->GetSubsystem<UDA_UIManagerSubsystem>())
		{
			UIManager->UpdateImageAtlasCoordinates(Icon, Item->GetAtlasCoordinates(), Item->GetSize());
		}
	}
	Icon->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
}

bool UDA_InventoryEquipmentSlotWidget::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	if (!InOperation || !InOperation->IsA<UDA_InventoryItem_DragDropOperation>()) return false;

	const UDA_InventoryDraggedItemWidget* DraggedWidget = CastChecked<UDA_InventoryDraggedItemWidget>(InOperation->DefaultDragVisual);
	Item = DraggedWidget->GetItem();

	UDA_InventoryComponent* Inventory = Item->GetOwnerInventory();
	if (ensure(Inventory != nullptr))
	{
		if (const UDA_InventoryItemFragment_Equipable* EquipmentFragment = Item->FindFragmentByClass<UDA_InventoryItemFragment_Equipable>())
		{
			if (EquipmentFragment->Slot == EquipmentSlot)
			{
				UpdateSlot(Item.Get());
			}
		}
	}
	
	return true;
}
