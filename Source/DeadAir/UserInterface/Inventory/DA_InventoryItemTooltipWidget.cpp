// CopyRight © Dead Air Game. All Rights Reserved.


#include "UserInterface/Inventory/DA_InventoryItemTooltipWidget.h"

#include "CommonTextBlock.h"
#include "Inventory/DA_InventoryItem.h"
#include "Inventory/DA_InventoryItemDefinition.h"

void UDA_InventoryItemTooltipWidget::InitializeTooltip(const UDA_InventoryItem* InItem)
{
	NameText->SetText(InItem->GetDefinition()->Name);
	DescriptionText->SetText(InItem->GetDefinition()->Description);

	//@TODO: change to LOCTEXT()
	WeightText->SetText(FText::FromString(FString::Printf(TEXT("%.2f kg"), InItem->GetDefinition()->Weight)));
}

