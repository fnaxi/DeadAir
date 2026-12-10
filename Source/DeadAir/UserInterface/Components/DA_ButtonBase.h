// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "CommonButtonBase.h"
#include "DA_ButtonBase.generated.h"

/**
 * 
 */
UCLASS(Abstract, meta = (Category = "Dead Air Components"))
class DEADAIR_API UDA_ButtonBase : public UCommonButtonBase
{
	GENERATED_BODY()

protected:
	UPROPERTY(meta=(BindWidgetOptional))
	TObjectPtr<class UCommonTextBlock> TextBlock;
	
	UPROPERTY(EditAnywhere, Category = Appearance)
	FText Text;

	virtual void NativePreConstruct() override;

#if WITH_EDITOR
	virtual const FText GetPaletteCategory() override { return FText::FromString(TEXT("Dead Air Components")); }
#endif // WITH_EDITOR
};
