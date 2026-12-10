// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Equipment/DA_EquipmentDefinition.h"
#include "DA_InventoryEquipmentSlotWidget.generated.h"

/**
 * 
 */
UCLASS(Abstract, meta = (Category = "Dead Air"))
class DEADAIR_API UDA_InventoryEquipmentSlotWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void UpdateSlot(class UDA_InventoryItem* InItem);
	
protected:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<class UImage> Icon;
	
	UPROPERTY(EditInstanceOnly)
	FGameplayTag EquipmentSlot;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<class UDA_InventoryDraggedItemWidget> DraggedItemWidgetClass;

	virtual void NativeOnInitialized() override;
	
	virtual void NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent, UDragDropOperation*& OutOperation) override;
	virtual void NativeOnDragCancelled(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;

	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	
#if WITH_EDITOR
	virtual const FText GetPaletteCategory() override { return FText::FromString(TEXT("Dead Air")); }
#endif // WITH_EDITOR
	
private:
	UPROPERTY()
	TWeakObjectPtr<UDA_InventoryItem> Item;

	UPROPERTY()
	TWeakObjectPtr<class UDA_EquipmentComponent> EquipmentComponent;
};
