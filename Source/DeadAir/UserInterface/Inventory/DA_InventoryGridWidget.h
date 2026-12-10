// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DA_InventoryGridWidget.generated.h"

class UDA_InventoryComponent;
class UDA_InventoryCellWidget;
class UDA_InventoryItemWidget;

/**
 * 
 */
UCLASS(Abstract, meta = (Category = "Dead Air"))
class DEADAIR_API UDA_InventoryGridWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Returns index of cell widget in cells widgets array from the specified cell coordinates. -1 if none found. */
	int32 GetCellIndex(const FIntPoint& InCoordinates) const;

	/** Reset all grid cells to their default color. */
	void ResetCellsToDefaultColor();

	FORCEINLINE TArray<TObjectPtr<UDA_InventoryCellWidget>> GetCellWidgets() const { return CellWidgets; }
	FORCEINLINE TArray<TObjectPtr<UDA_InventoryItemWidget>> GetItemWidgets() const { return ItemWidgets; }
	
protected:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<class UGridPanel> Grid;
	
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UDA_InventoryCellWidget> CellWidgetClass;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UDA_InventoryItemWidget> ItemWidgetClass;

	virtual void NativeOnInitialized() override;

#if WITH_EDITOR
	virtual const FText GetPaletteCategory() override { return FText::FromString(TEXT("Dead Air")); }
#endif // WITH_EDITOR
	
private:
	UPROPERTY()
	TArray<TObjectPtr<UDA_InventoryCellWidget>> CellWidgets;

	UPROPERTY()
	TArray<TObjectPtr<UDA_InventoryItemWidget>> ItemWidgets;
	
	UPROPERTY()
	TWeakObjectPtr<UDA_InventoryComponent> Inventory;
	
	void UpdateItems();
	
	void CreateCells();
	void CreateItems();

	void ChangeItemsLayer(int32 Layer);
	
	void OnCellCreated(UDA_InventoryCellWidget* Widget) const;
	
	void OnItemCreated(UDA_InventoryItemWidget* Widget) const;
	void OnItemRemoved(UDA_InventoryItemWidget* Widget) const;
};
