// CopyRight © Dead Air Game. All Rights Reserved.


#include "UserInterface/Inventory/DA_InventoryWidget.h"

#include "CommonCustomNavigation.h"
#include "DA_InventoryCellWidget.h"
#include "DA_InventoryItemWidget.h"
#include "DA_MiscUtils.h"
#include "Input/CommonUIInputTypes.h"

void UDA_InventoryWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	GamepadNavigation->OnNavigationEvent.BindDynamic(this, &UDA_InventoryWidget::OnGamepadNavigation);
}

void UDA_InventoryWidget::NativeDestruct()
{
	GamepadNavigation->OnNavigationEvent.Unbind();
	
	Super::NativeDestruct();
}

void UDA_InventoryWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	ENSURE_KISMET(!CloseInventoryInputAction.IsNull())
	{
		RegisterUIActionBinding(FBindUIActionArgs(CloseInventoryInputAction, true, BIND_UOBJECT_DELEGATE(FSimpleDelegate, CloseInventory)));
	}
}

UWidget* UDA_InventoryWidget::NativeGetDesiredFocusTarget() const
{
	return Super::NativeGetDesiredFocusTarget();
}

void UDA_InventoryWidget::CloseInventory()
{
	DeactivateWidget();
}

void UDA_InventoryWidget::FocusItemAtCell(FIntPoint Cell)
{
}

bool UDA_InventoryWidget::OnGamepadNavigation(EUINavigation NavigationType)
{
	if (!Grid) return false;
	
	// Grid->GetCellWidgets()[Grid->GetCellIndex( FIntPoint(0, 0) )];
	
	return true;
}

