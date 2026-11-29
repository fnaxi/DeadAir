// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "CommonGameInstance.h"
#include "DA_GameInstance.generated.h"

/**
 * 
 */
UCLASS()
class DEADAIR_API UDA_GameInstance : public UCommonGameInstance
{
	GENERATED_BODY()

public:
	virtual void Init() override;
};
