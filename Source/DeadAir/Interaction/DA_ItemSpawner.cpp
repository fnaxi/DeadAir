// CopyRight © Dead Air Game. All Rights Reserved.


#include "DA_ItemSpawner.h"

#include "DA_LogChannels.h"
#include "Components/BoxComponent.h"
#include "Inventory/DA_InventoryComponent.h"
#include "Inventory/DA_InventoryItemDefinition.h"
#include "Player/DA_Character.h"

// Sets default values
ADA_ItemSpawner::ADA_ItemSpawner()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	Collision = CreateDefaultSubobject<UBoxComponent>(TEXT("Collision"));
	Collision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Collision->SetCollisionResponseToAllChannels(ECR_Ignore);
	Collision->SetCollisionResponseToChannel(ECC_Visibility, ECR_Overlap);
	SetRootComponent(Collision);
	
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMesh->SetupAttachment(Collision);
	
	SkeletalMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMesh"));
	SkeletalMesh->SetupAttachment(Collision);
}

void ADA_ItemSpawner::OnInteracted(ADA_Character* Character)
{
	check(Character);

	UDA_InventoryComponent* Inventory = Character->FindComponentByClass<UDA_InventoryComponent>();
	if (ensure(Inventory))
	{
		Inventory->AddNewItem(ItemDefinition);
		Destroy();
	}
}

void ADA_ItemSpawner::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	if (ItemDefinition && ensure(!ItemDefinition->StaticMesh.IsNull() || !ItemDefinition->SkeletalMesh.IsNull()))
	{
		if (SkeletalMesh && !ItemDefinition->SkeletalMesh.IsNull())
		{
			SkeletalMesh->SetSkeletalMeshAsset(ItemDefinition->SkeletalMesh.LoadSynchronous());
		}
		if (StaticMesh && !ItemDefinition->StaticMesh.IsNull())
		{
			StaticMesh->SetStaticMesh(ItemDefinition->StaticMesh.LoadSynchronous());
		}
	}
	else
	{
		UE_LOG(X_DeadAir, Warning, TEXT("%s has no item definition set!"), *GetName())
	}
}

// Called when the game starts or when spawned
void ADA_ItemSpawner::BeginPlay()
{
	Super::BeginPlay();
}

