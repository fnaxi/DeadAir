// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "DA_WeaponBase.h"
#include "DA_GunBase.generated.h"

UCLASS(Abstract)
class DEADAIR_API ADA_GunBase : public ADA_WeaponBase
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ADA_GunBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
};
