// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "UserInterface/DA_ActivatableWidget.h"
#include "DA_InventoryWidget.generated.h"

/**
 * 
 */
UCLASS(Abstract)
class DEADAIR_API UDA_InventoryWidget : public UDA_ActivatableWidget
{
	GENERATED_BODY()

protected:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<class UDA_InventoryGridWidget> Grid;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<class UCommonCustomNavigation> GamepadNavigation;
	
	UPROPERTY(EditDefaultsOnly)
	FDataTableRowHandle CloseInventoryInputAction;

	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	virtual void NativeOnInitialized() override;;
	
	virtual UWidget* NativeGetDesiredFocusTarget() const override;
	
private:
	int32 FocusedItemIndex = 0;
	FGameplayTag FocusedEquipment;
	
	UFUNCTION()
	bool OnGamepadNavigation(EUINavigation NavigationType);
	
	void CloseInventory();

	void FocusItemAtCell(FIntPoint Cell);
};
