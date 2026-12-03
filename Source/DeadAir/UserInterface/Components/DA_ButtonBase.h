// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "CommonButtonBase.h"
#include "DA_ButtonBase.generated.h"

/**
 * 
 */
UCLASS(Abstract)
class DEADAIR_API UDA_ButtonBase : public UCommonButtonBase
{
	GENERATED_BODY()

protected:
	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<class UCommonTextBlock> TextBlock;
	
	UPROPERTY(EditAnywhere, Category = Appearance)
	FText Text;

	virtual void NativePreConstruct() override;
};
