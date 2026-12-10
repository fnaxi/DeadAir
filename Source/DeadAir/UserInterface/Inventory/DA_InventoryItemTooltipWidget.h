// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DA_InventoryItemTooltipWidget.generated.h"

/**
 * 
 */
UCLASS(Abstract, meta = (Category = "Dead Air"))
class DEADAIR_API UDA_InventoryItemTooltipWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void InitializeTooltip(const class UDA_InventoryItem* InItem);
	
protected:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<class UCommonTextBlock> NameText;
	
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UCommonTextBlock> DescriptionText;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UCommonTextBlock> WeightText;

#if WITH_EDITOR
	virtual const FText GetPaletteCategory() override { return FText::FromString(TEXT("Dead Air")); }
#endif // WITH_EDITOR
};
