// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameUIManagerSubsystem.h"
#include "DA_UIManagerSubsystem.generated.h"

/**
 * 
 */
UCLASS(Config = Game)
class DEADAIR_API UDA_UIManagerSubsystem : public UGameUIManagerSubsystem
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = UserInterface)
	void UpdateImageAtlasCoordinates(class UImage* Image, const FIntPoint& Coordinates, const FIntPoint& Size);
	
};
