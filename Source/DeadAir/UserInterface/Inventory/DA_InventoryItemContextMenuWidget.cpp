// CopyRight © Dead Air Game. All Rights Reserved.


#include "DA_InventoryItemContextMenuWidget.h"

#include "CommonButtonBase.h"

void UDA_InventoryItemContextMenuWidget::InitializeMenu(class UDA_InventoryItem* InItem)
{
}

void UDA_InventoryItemContextMenuWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	UseButton->OnClicked().AddWeakLambda(this, [this]() { Choose(EDA_InventoryItemContextMenuAction::Use); });
	DropButton->OnClicked().AddWeakLambda(this, [this]() { Choose(EDA_InventoryItemContextMenuAction::Drop); });
}

void UDA_InventoryItemContextMenuWidget::Choose(const EDA_InventoryItemContextMenuAction Action)
{
	OnActionChosen.Execute(Action);
	FSlateApplication::Get().DismissMenuByWidget(TakeWidget());
}

