// CopyRight © Dead Air Game. All Rights Reserved.


#include "DA_InteractableItem.h"

#include "DA_LogChannels.h"
#include "DA_MiscUtils.h"
#include "Components/BoxComponent.h"
#include "Inventory/DA_InventoryComponent.h"
#include "Inventory/DA_InventoryItem.h"
#include "Inventory/DA_InventoryItemDefinition.h"
#include "Materials/MaterialExpressionSceneColor.h"
#include "Player/DA_Character.h"

// Sets default values
ADA_InteractableItem::ADA_InteractableItem()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	PickupBox = CreateDefaultSubobject<UBoxComponent>(TEXT("Collision"));
	PickupBox->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	PickupBox->SetCollisionResponseToAllChannels(ECR_Block);
	PickupBox->SetSimulatePhysics(true);
	SetRootComponent(PickupBox);

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMesh->SetupAttachment(PickupBox);

	SkeletalMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMesh"));
	SkeletalMesh->SetupAttachment(PickupBox);
}

void ADA_InteractableItem::OnInteracted(ADA_Character* Character)
{
	check(Character);

	UDA_InventoryComponent* Inventory = Character->FindComponentByClass<UDA_InventoryComponent>();
	if (ensure(Inventory))
	{
		if (SpawnItemDefinition)
		{
			Inventory->AddNewItem(SpawnItemDefinition);
		}
		else
		{
			check(Item);

			Inventory->PickupItem(Item);
		}
		Destroy();
	}
}

void ADA_InteractableItem::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	UpdateItem();
}

void ADA_InteractableItem::SetItem(class UDA_InventoryItem* InItem)
{
	check(InItem);
	Item = InItem;

	UpdateItem();
}

// Called when the game starts or when spawned
void ADA_InteractableItem::BeginPlay()
{
	Super::BeginPlay();
}

void ADA_InteractableItem::UpdateItem()
{
	UDA_InventoryItemDefinition* Definition = (Item ? Item->GetDefinition() : SpawnItemDefinition.Get());
	if (Definition && ensure(!Definition->StaticMesh.IsNull() || !Definition->SkeletalMesh.IsNull()))
	{
		if (SkeletalMesh && !Definition->SkeletalMesh.IsNull())
		{
			SkeletalMesh->SetSkeletalMeshAsset(Definition->SkeletalMesh.LoadSynchronous());

			const FBoxSphereBounds Bounds = SkeletalMesh->GetLocalBounds();
			PickupBox->SetBoxExtent(Bounds.BoxExtent);
			
			SkeletalMesh->SetRelativeLocation( -(Bounds.Origin) );
		}
		else if (StaticMesh && !Definition->StaticMesh.IsNull())
		{
			StaticMesh->SetStaticMesh(Definition->StaticMesh.LoadSynchronous());
			
			FVector MinBounds, MaxBounds;
			StaticMesh->GetLocalBounds(MinBounds, MaxBounds);
			
			//@TODO: pickup box extent for static meshes
			// PickupBox->SetBoxExtent();
		}
	}
	else
	{
		UE_LOG(X_DeadAir, Warning, TEXT("%s has no item definition set!"), *GetName())
	}
}

