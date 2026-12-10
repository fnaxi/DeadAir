// CopyRight © Dead Air Game. All Rights Reserved.


#include "DA_InventoryEquipmentSlotWidget.h"

#include "DA_InventoryDraggedItemWidget.h"
#include "DA_InventoryItem_DragDropOperation.h"
#include "DA_LogChannels.h"
#include "DA_MiscUtils.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Components/Image.h"
#include "Equipment/DA_EquipmentComponent.h"
#include "Inventory/DA_InventoryComponent.h"
#include "Inventory/DA_InventoryItem.h"
#include "Equipment/DA_InventoryItemFragment_Equipable.h"
#include "UserInterface/DA_UIManagerSubsystem.h"

void UDA_InventoryEquipmentSlotWidget::UpdateSlot(UDA_InventoryItem* InItem)
{
	Item = InItem;
	if (!Item.IsValid())
	{
		EquipmentComponent->UnequipItem(EquipmentSlot);

		Icon->SetVisibility(ESlateVisibility::Hidden);
	}
	else
	{		
		EquipmentComponent->EquipItem(EquipmentSlot, Item.Get());
		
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
	
	EquipmentComponent = GetOwningPlayerPawn()->FindComponentByClass<UDA_EquipmentComponent>();
	check(EquipmentComponent.IsValid());
}

void UDA_InventoryEquipmentSlotWidget::NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent, UDragDropOperation*& OutOperation)
{
	Super::NativeOnDragDetected(InGeometry, InMouseEvent, OutOperation);
	
	ENSURE_KISMET(DraggedItemWidgetClass)
	{
		UDA_InventoryDraggedItemWidget* DraggedWidget = CreateWidget<UDA_InventoryDraggedItemWidget>(GetOwningPlayer(), DraggedItemWidgetClass);
		if (Item.IsValid())
		{
			DraggedWidget->SetItem(Item.Get(), Item->OwnerInventory->GetCellSize());

			if (UDA_InventoryItem_DragDropOperation* DragDropOperation = NewObject<UDA_InventoryItem_DragDropOperation>(this))
			{
				DragDropOperation->Payload = this;
				DragDropOperation->DefaultDragVisual = DraggedWidget;

				OutOperation = DragDropOperation;
				
				UpdateSlot(nullptr);
			}
		}
	}
}

void UDA_InventoryEquipmentSlotWidget::NativeOnDragCancelled(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	Super::NativeOnDragCancelled(InDragDropEvent, InOperation);
	
	const UDA_InventoryDraggedItemWidget* DraggedWidget = CastChecked<UDA_InventoryDraggedItemWidget>(InOperation->DefaultDragVisual);

	UDA_InventoryItem* DraggedItem = DraggedWidget->GetItem();
	check(DraggedItem && DraggedItem->OwnerInventory.IsValid());

	UpdateSlot(DraggedItem);
}

bool UDA_InventoryEquipmentSlotWidget::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	if (!InOperation || !InOperation->IsA<UDA_InventoryItem_DragDropOperation>()) return false;

	const UDA_InventoryDraggedItemWidget* DraggedWidget = CastChecked<UDA_InventoryDraggedItemWidget>(InOperation->DefaultDragVisual);

	UDA_InventoryItem* DraggedItem = DraggedWidget->GetItem();
	check(DraggedItem && DraggedItem->OwnerInventory.IsValid());
	
	if (const UDA_InventoryItemFragment_Equipable* EquipmentFragment = DraggedItem->FindFragmentByClass<UDA_InventoryItemFragment_Equipable>())
	{
		if (EquipmentFragment->EquipmentDefinition->AllowedSlots.HasTag(EquipmentSlot))
		{
			if (Item.IsValid()) // this slot is already occupied
			{
				/*if (DraggedItem->GetEquippedTag().IsValid()) // item was moved from another equipment slot
				{
					//@TODO: EquipmentComponent
					
					// unequip Item
					// equip DraggedItem

					//UpdateSlot(Item.Get());
					//return true;
				}
				else
				{
				}*/
				return false;
			}

			UpdateSlot(DraggedItem); // Item is now DraggedItem
			
			UDA_InventoryComponent* InventoryComponent = Item->OwnerInventory.Get();
			return InventoryComponent->MoveItem(Item.Get(), INDEX_NONE); // MoveItem() with INDEX_NONE always will return true btw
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

FReply UDA_InventoryEquipmentSlotWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	return UWidgetBlueprintLibrary::DetectDragIfPressed(InMouseEvent, this, EKeys::LeftMouseButton).NativeReply;
}

