// CopyRight © Dead Air Game. All Rights Reserved.


#include "UserInterface/Inventory/DA_InventoryItemWidgetBase.h"

#include "Components/Image.h"
#include "Components/SizeBox.h"
#include "Inventory/DA_InventoryItem.h"
#include "Inventory/DA_InventoryItemDefinition.h"
#include "UserInterface/DA_UIManagerSubsystem.h"

void UDA_InventoryItemWidgetBase::InitializeSlot(UDA_InventoryItem* InItem, const float InCellSize)
{
	Item = InItem;

	SetSlotSize(InCellSize);
	if (const UGameInstance* GameInstance = GetGameInstance())
	{
		if (UDA_UIManagerSubsystem* UIManager = GameInstance->GetSubsystem<UDA_UIManagerSubsystem>())
		{
			UIManager->UpdateImageAtlasCoordinates(Icon, Item->GetDefinition()->AtlasCoordinates, Item->GetDefinition()->Size);
		}
	}
}

void UDA_InventoryItemWidgetBase::SetSlotSize(const float Size) const
{
	const FVector2D NewSize = FVector2D(Item->GetDefinition()->Size.X * Size, Item->GetDefinition()->Size.Y * Size);

	Box->SetWidthOverride(NewSize.X);
	Box->SetHeightOverride(NewSize.Y);
}

