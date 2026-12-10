// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "DA_InventoryItemWidgetBase.generated.h"

/**
 * 
 */
UCLASS(Abstract, meta = (Category = "Dead Air"))
class DEADAIR_API UDA_InventoryItemWidgetBase : public UCommonUserWidget
{
	GENERATED_BODY()

public:
	virtual void SetItem(class UDA_InventoryItem* InItem, const float InCellSize);

	FORCEINLINE	UDA_InventoryItem* GetItem() const { return Item.Get(); }
	
protected:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<class USizeBox> Box;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<class UImage> Icon;
	
	UPROPERTY()
	TWeakObjectPtr<UDA_InventoryItem> Item;

	void SetSlotSize(float Size) const;

#if WITH_EDITOR
	virtual const FText GetPaletteCategory() override { return FText::FromString(TEXT("Dead Air")); }
#endif // WITH_EDITOR
};
