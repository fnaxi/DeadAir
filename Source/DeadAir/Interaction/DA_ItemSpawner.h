// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "DA_InteractableInterface.h"
#include "GameFramework/Actor.h"
#include "DA_ItemSpawner.generated.h"

UCLASS()
class DEADAIR_API ADA_ItemSpawner : public AActor, public IDA_InteractableInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ADA_ItemSpawner();

	virtual void OnInteracted(class ADA_Character* Character) override;
	virtual void OnConstruction(const FTransform& Transform) override;

protected:
	UPROPERTY(VisibleAnywhere, Category = Components)
	TObjectPtr<class UBoxComponent> Collision;

	UPROPERTY(VisibleAnywhere, Category = Components)
	TObjectPtr<UStaticMeshComponent> StaticMesh;

	UPROPERTY(VisibleAnywhere, Category = Components)
	TObjectPtr<USkeletalMeshComponent> SkeletalMesh;

	UPROPERTY(EditInstanceOnly, Category = Gameplay)
	TObjectPtr<class UDA_InventoryItemDefinition> ItemDefinition;

	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
};
