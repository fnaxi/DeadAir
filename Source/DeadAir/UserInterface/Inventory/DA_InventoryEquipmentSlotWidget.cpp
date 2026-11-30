// CopyRight © Dead Air Game. All Rights Reserved.


#include "DA_InventoryEquipmentSlotWidget.h"

#include "DA_InventoryDraggedItemWidget.h"
#include "DA_InventoryItem_DragDropOperation.h"
#include "DA_LogChannels.h"
#include "Components/Image.h"
#include "Inventory/DA_InventoryComponent.h"
#include "Inventory/DA_InventoryItem.h"
#include "Equipment/DA_InventoryItemFragment_Equipable.h"
#include "UserInterface/DA_UIManagerSubsystem.h"

void UDA_InventoryEquipmentSlotWidget::UpdateSlot(UDA_InventoryItem* InItem)
{
	Item = InItem;

	if (!Item.IsValid())
	{
		Icon->SetVisibility(ESlateVisibility::Hidden);
	}
	else
	{
		if (const UGameInstance* GameInstance = GetGameInstance())
		{
			if (UDA_UIManagerSubsystem* UIManager = GameInstance->GetSubsystem<UDA_UIManagerSubsystem>())
			{
				UIManager->UpdateImageAtlasCoordinates(Icon, Item->GetDefinition()->AtlasCoordinates, Item->GetDefinition()->Size);
			}
		}
		Icon->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	}
}

void UDA_InventoryEquipmentSlotWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	UpdateSlot(nullptr);
}

bool UDA_InventoryEquipmentSlotWidget::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	if (!InOperation || !InOperation->IsA<UDA_InventoryItem_DragDropOperation>()) return false;

	const UDA_InventoryDraggedItemWidget* DraggedWidget = CastChecked<UDA_InventoryDraggedItemWidget>(InOperation->DefaultDragVisual);

	Item = DraggedWidget->GetItem();
	check(Item.IsValid() && Item->OwnerInventory.IsValid());

	if (const UDA_InventoryItemFragment_Equipable* EquipmentFragment = Item->FindFragmentByClass<UDA_InventoryItemFragment_Equipable>())
	{
		if (EquipmentFragment->EquipmentDefinition->AllowedSlots.HasTag(EquipmentSlot))
		{
			UpdateSlot(Item.Get());

			return Item->OwnerInventory->MoveItem(Item.Get(), INDEX_NONE);
		}
		else
		{
			UE_LOG(X_Equipment, Verbose, TEXT("Can't place item in equipment slot because it has no allowed tags"))
		}
	}
	else
	{
		UE_LOG(X_Equipment, Verbose, TEXT("Can't place item in equipment slot because it does not have equipable fragment"))
	}
	
	return false;
}
