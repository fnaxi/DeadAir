// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DA_InventoryItemContextMenuWidget.generated.h"

UENUM()
enum class EDA_InventoryItemContextMenuAction : uint8
{
	Use,
	Drop
};

DECLARE_DELEGATE_OneParam(FDA_OnInventoryItemContextActionChosenEvent, EDA_InventoryItemContextMenuAction)

/**
 * 
 */
UCLASS(Abstract, meta = (Category = "Dead Air"))
class DEADAIR_API UDA_InventoryItemContextMenuWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void InitializeMenu(class UDA_InventoryItem* InItem);

	FDA_OnInventoryItemContextActionChosenEvent OnActionChosen;

protected:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<class UCommonButtonBase> UseButton;
	
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<class UCommonButtonBase> DropButton;

	virtual void NativeOnInitialized() override;
	
private:
	void Choose(EDA_InventoryItemContextMenuAction Action);

#if WITH_EDITOR
	virtual const FText GetPaletteCategory() override { return FText::FromString(TEXT("Dead Air")); }
#endif // WITH_EDITOR
};
