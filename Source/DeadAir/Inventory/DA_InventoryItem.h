// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "DA_InventoryComponent.h"
#include "DA_InventoryItem.generated.h"

/**
 * 
 */
UCLASS(Blueprintable, BlueprintType)
class DEADAIR_API UDA_InventoryItem : public UObject
{
	GENERATED_BODY()

public:
	UDA_InventoryItem(const FObjectInitializer& ObjectInitializer);

	UFUNCTION(BlueprintPure, Category=Inventory)
	UDA_InventoryComponent* GetOwnerInventory() const { return OwnerInventory.Get(); }
	
	void SetOwningInventory(UDA_InventoryComponent* InInventory);
	void SetDefinition(UDA_InventoryItemDefinition* InDefinition);
	
	/** Stores the first cell coordinates (top-left cell of our item) where we stored this item in the grid. */
	void SetStartCoordinates(const FIntPoint& Coordinates);

	//@TODO: revisit this
	bool IsEquipped() const { return GetStartCoordinates() == INDEX_NONE; }

	/**
	 * Calculates how many cells are needed to store this item based on Size.
	 *
	 * @return An array of cell(s) coordinates relative to StartCoordinates.
	 */
	TArray<FIntPoint> GetSizeInCells() const;

	FIntPoint GetCoordinatesFromHover(const FIntPoint& HoveredCoordinates) const;
	FORCEINLINE const FIntPoint& GetStartCoordinates() const { return StartCoordinates; }

	FText		GetItemName()			const;
	FText		GetItemDescription()	const;
	FIntPoint	GetSize()				const;
	FIntPoint	GetAtlasCoordinates()	const;
	float		GetWeight()				const;

	UFUNCTION(BlueprintCallable, BlueprintPure=false, meta=(DeterminesOutputType=FragmentClass))
	const class UDA_InventoryItemFragment* FindFragmentByClass(TSubclassOf<UDA_InventoryItemFragment> FragmentClass) const;

	template <typename ResultClass> const ResultClass* FindFragmentByClass() const
	{
		return (ResultClass*)FindFragmentByClass(ResultClass::StaticClass());
	}
	
private:
	/** Item's owning inventory component reference. */
	UPROPERTY()
	TWeakObjectPtr<UDA_InventoryComponent> OwnerInventory;

	UPROPERTY()
	TObjectPtr<UDA_InventoryItemDefinition> Definition;
	
	/** First grid cell (top-left corner of the item) coordinates where an empty space that can fit this item was found. */
	FIntPoint StartCoordinates;
};
