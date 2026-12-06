// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "DA_InventoryItemDefinition.generated.h"

class UDA_InventoryItem;

/**
 * Represents a fragment of an item definition.
 */
UCLASS(MinimalAPI, DefaultToInstanced, EditInlineNew, Abstract)
class UDA_InventoryItemFragment : public UObject
{
	GENERATED_BODY()

public:
	virtual void OnInstanceCreated(UDA_InventoryItem* Instance) const {}
};

/**
 * 
 */
UCLASS(BlueprintType)
class DEADAIR_API UDA_InventoryItemDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Display)
	FText Name;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Display)
	FText Description;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Display)
	FIntPoint AtlasCoordinates = FIntPoint(1);
	
	/** How big is this item in columns and rows (X=Columns, Y=Rows). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Display)
	FIntPoint Size = FIntPoint(1);
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Apperance)
	TSoftObjectPtr<USkeletalMesh> SkeletalMesh;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Apperance)
	TSoftObjectPtr<UStaticMesh> StaticMesh;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = General)
	float Weight = 0.5f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = General)
	TSubclassOf<UDA_InventoryItem> ItemClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category = General)
	TArray<TObjectPtr<UDA_InventoryItemFragment>> Fragments;

public:
	const UDA_InventoryItemFragment* FindFragmentByClass(const TSubclassOf<UDA_InventoryItemFragment>& FragmentClass) const;
};

UCLASS()
class UDA_InventoryFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, meta=(DeterminesOutputType=FragmentClass))
	static const UDA_InventoryItemFragment* FindItemDefinitionFragment(TSubclassOf<UDA_InventoryItemDefinition> ItemDef, TSubclassOf<UDA_InventoryItemFragment> FragmentClass);
};
