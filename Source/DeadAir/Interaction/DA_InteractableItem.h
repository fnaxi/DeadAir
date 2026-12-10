// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "DA_InteractableInterface.h"
#include "GameFramework/Actor.h"
#include "DA_InteractableItem.generated.h"

UCLASS()
class DEADAIR_API ADA_InteractableItem : public AActor, public IDA_InteractableInterface
{
	GENERATED_BODY()

	friend class UDA_InventoryComponent;

public:
	// Sets default values for this actor's properties
	ADA_InteractableItem();

	void SetItem(class UDA_InventoryItem* InItem);

	virtual void OnInteracted(ADA_Character* Character) override;
	virtual void OnConstruction(const FTransform& Transform) override;
	
protected:
	UPROPERTY(VisibleAnywhere, Category = Components)
	TObjectPtr<class UBoxComponent> PickupBox;

	UPROPERTY(VisibleAnywhere, Category = Components)
	TObjectPtr<UStaticMeshComponent> StaticMesh;

	UPROPERTY(VisibleAnywhere, Category = Components)
	TObjectPtr<USkeletalMeshComponent> SkeletalMesh;

	UPROPERTY(EditInstanceOnly, Category = Gameplay)
	TObjectPtr<class UDA_InventoryItemDefinition> SpawnItemDefinition;

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

private:
	UPROPERTY()
	TObjectPtr<class UDA_InventoryItem> Item;
	
	void UpdateItem();
};
