// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Components/ActorComponent.h"
#include "DA_EquipmentComponent.generated.h"

/**
 * 
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class DEADAIR_API UDA_EquipmentComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UDA_EquipmentComponent();

	class UDA_InventoryItem* GetItem(FGameplayTag InTag);

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

private:
	TMap<FGameplayTag, TObjectPtr<UDA_InventoryItem>> Equipment;
};
