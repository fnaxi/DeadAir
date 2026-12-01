// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "DA_InventoryItemDefinition.h"
#include "GameplayTagContainer.h"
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

	/** Item's owning inventory component reference. */
	UPROPERTY()
	TWeakObjectPtr<class UDA_InventoryComponent> OwnerInventory;
	
	void SetDefinition(UDA_InventoryItemDefinition* InDefinition);
	FORCEINLINE UDA_InventoryItemDefinition* GetDefinition() const { return Definition; };
	
	/** Stores the first cell coordinates (top-left cell of our item) where this item was stored in the grid. */
	void SetStartCoordinates(const FIntPoint& Coordinates) { StartCoordinates = Coordinates; }
	FORCEINLINE const FIntPoint& GetStartCoordinates() const { return StartCoordinates; }

	void SetEquippedTag(const FGameplayTag InTag) { EquippedTag = InTag; }
	FORCEINLINE FGameplayTag GetEquippedTag() const { return EquippedTag; }

	FIntPoint GetCoordinatesFromHover(const FIntPoint& HoveredCoordinates) const;

	/** Check if item is inside the grid (we set StartCoordinates to INDEX_NONE if it's equipped for example). */
	bool IsInGrid() const { return GetStartCoordinates() != INDEX_NONE; }

	/**
	 * Calculates how many cells are needed to store this item based on Size.
	 *
	 * @return An array of cell(s) coordinates relative to StartCoordinates.
	 */
	TArray<FIntPoint> GetSizeInCells() const;
	
	UFUNCTION(BlueprintCallable, BlueprintPure=false, meta=(DeterminesOutputType=FragmentClass))
	const class UDA_InventoryItemFragment* FindFragmentByClass(TSubclassOf<UDA_InventoryItemFragment> FragmentClass) const;

	template <typename ResultClass> const ResultClass* FindFragmentByClass() const
	{
		return (ResultClass*)FindFragmentByClass(ResultClass::StaticClass());
	}

	void PrintDebugInfo() const;

private:
	UPROPERTY()
	TObjectPtr<UDA_InventoryItemDefinition> Definition;
	
	/** Stores the first cell coordinates (top-left cell) where this item was stored in the grid. */
	FIntPoint StartCoordinates;

	/** Stores equipment slot if the item is equipped right now. */
	FGameplayTag EquippedTag;
};
