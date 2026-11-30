// CopyRight © Dead Air Game. All Rights Reserved.


#include "Inventory/DA_InventoryItem.h"

#include "DA_InventoryComponent.h"
#include "DA_LogChannels.h"
#include "Inventory/DA_InventoryItemDefinition.h"

UDA_InventoryItem::UDA_InventoryItem(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void UDA_InventoryItem::SetDefinition(UDA_InventoryItemDefinition* InDefinition)
{
	check(InDefinition);
	Definition = InDefinition;
}

void UDA_InventoryItem::SetStartCoordinates(const FIntPoint& Coordinates)
{
	StartCoordinates = Coordinates;
}

TArray<FIntPoint> UDA_InventoryItem::GetSizeInCells() const
{
	TArray<FIntPoint> ItemSize;

	for (int32 X = 0; X < Definition->Size.X; X++)
	{
		for (int32 Y = 0; Y < Definition->Size.Y; Y++)
		{
			ItemSize.Add(FIntPoint(X, Y));
		}
	}

	return ItemSize;
}

FIntPoint UDA_InventoryItem::GetCoordinatesFromHover(const FIntPoint& HoveredCoordinates) const
{
	return FIntPoint(HoveredCoordinates.X - ((Definition->Size.X - 1) / 2), HoveredCoordinates.Y - ((Definition->Size.Y - 1) / 2));
}

const UDA_InventoryItemFragment* UDA_InventoryItem::FindFragmentByClass(const TSubclassOf<UDA_InventoryItemFragment> FragmentClass) const
{
	if ((Definition != nullptr) && (FragmentClass != nullptr))
	{
		return Definition->FindFragmentByClass(FragmentClass);
	}

	return nullptr;
}

void UDA_InventoryItem::PrintDebugInfo() const
{
	UE_LOG(X_Inventory, VeryVerbose, TEXT("%s's items: %s (%s): Name/\"%s\" Size/%s IsInGrid/%s"), *OwnerInventory.Get()->GetOwner()->GetName(), *GetName(), *StartCoordinates.ToString(), *GetDefinition()->Name.ToString(), *GetDefinition()->Size.ToString(), (IsInGrid() ? TEXT("True") : TEXT("False")))
}

