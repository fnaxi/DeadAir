// CopyRight © Dead Air Game. All Rights Reserved.


#include "UserInterface/Inventory/DA_InventoryItemWidget.h"

#include "DA_InventoryItemContextMenuWidget.h"
#include "DA_LogChannels.h"
#include "DA_MiscUtils.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Components/Image.h"
#include "Components/PanelWidget.h"
#include "Inventory/DA_InventoryComponent.h"
#include "Inventory/DA_InventoryItem.h"
#include "UserInterface/Inventory/DA_InventoryItemTooltipWidget.h"
#include "UserInterface/Inventory/DA_InventoryDraggedItemWidget.h"
#include "UserInterface/Inventory/DA_InventoryItem_DragDropOperation.h"

void UDA_InventoryItemWidget::SetItem(UDA_InventoryItem* InItem, const float InSize)
{
	Super::SetItem(InItem, InSize);

	ENSURE_KISMET(TooltipClass)
	{
		UDA_InventoryItemTooltipWidget* Widget = CreateWidget<UDA_InventoryItemTooltipWidget>(GetOwningPlayer(), TooltipClass);

		Widget->InitializeTooltip(Item.Get());
		SetToolTip(Widget);
	}
}

void UDA_InventoryItemWidget::NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent, UDragDropOperation*& OutOperation)
{
	Super::NativeOnDragDetected(InGeometry, InMouseEvent, OutOperation);

	UE_LOG(X_Inventory, Verbose, TEXT("%s: Drag&Drop was detected for %s item"), *Item->OwnerInventory->GetOwner()->GetName(), *Item->GetName())

	ENSURE_KISMET(DraggedItemWidgetClass)
	{
		if (UDA_InventoryDraggedItemWidget* DraggedWidget = CreateWidget<UDA_InventoryDraggedItemWidget>(GetOwningPlayer(), DraggedItemWidgetClass))
		{
			DraggedWidget->SetItem(Item.Get(), Item->OwnerInventory->GetCellSize());

			if (UDA_InventoryItem_DragDropOperation* DragDropOperation = NewObject<UDA_InventoryItem_DragDropOperation>(this))
			{
				DragDropOperation->Payload = this;
				DragDropOperation->DefaultDragVisual = DraggedWidget;

				OnBeginDrag.Execute();
			
				OutOperation = DragDropOperation;
			}
		}
	}
}

void UDA_InventoryItemWidget::NativeOnDragCancelled(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	Super::NativeOnDragCancelled(InDragDropEvent, InOperation);

	UE_LOG(X_Inventory, Verbose, TEXT("%s: Drag&Drop operation was canceled"), *Item->OwnerInventory->GetOwner()->GetName())
	OnEndDrag.Execute();
}

bool UDA_InventoryItemWidget::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	Super::NativeOnDrop(InGeometry, InDragDropEvent, InOperation);

	UE_LOG(X_Inventory, Verbose, TEXT("%s: Drag&Drop operation has ended"), *Item->OwnerInventory->GetOwner()->GetName())
	OnEndDrag.Execute();
	return true;
}

FReply UDA_InventoryItemWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (InMouseEvent.GetEffectingButton() == EKeys::RightMouseButton)
	{
		OpenContextMenu(InMouseEvent);
		return FReply::Handled();
	}
	
	return UWidgetBlueprintLibrary::DetectDragIfPressed(InMouseEvent, this, EKeys::LeftMouseButton).NativeReply;
}

void UDA_InventoryItemWidget::OpenContextMenu(const FPointerEvent& MouseEvent)
{
	ENSURE_KISMET(ContextMenuClass)
	{
		UDA_InventoryItemContextMenuWidget* Widget = CreateWidget<UDA_InventoryItemContextMenuWidget>(GetOwningPlayer(), ContextMenuClass);

		check(Item.IsValid());
		Widget->InitializeMenu(Item.Get());
		Widget->OnActionChosen.BindUObject(this, &ThisClass::HandleContextActionChosen);

		if (const TSharedPtr<IMenu> ExistingContextMenu = ActiveContextMenu.Pin())
		{
			ExistingContextMenu->Dismiss();
		}

		const FWidgetPath Path = MouseEvent.GetEventPath() ? *MouseEvent.GetEventPath() : FWidgetPath();
	 
		ActiveContextMenu = FSlateApplication::Get().PushMenu(TakeWidget(), Path, Widget->TakeWidget(),
			MouseEvent.GetScreenSpacePosition(), FPopupTransitionEffect(FPopupTransitionEffect::ContextMenu));
	}
}

void UDA_InventoryItemWidget::HandleContextActionChosen(const EDA_InventoryItemContextMenuAction InAction)
{
	if (InAction == EDA_InventoryItemContextMenuAction::Drop)
	{
		UDA_InventoryComponent* InventoryComponent = Item->OwnerInventory.Get();
		check(InventoryComponent);
		
		InventoryComponent->RemoveItem(Item.Get());
	}
}

