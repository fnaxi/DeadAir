// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "DevWatermarkSettings.generated.h"

/**
 * 
 */
UCLASS( Config = DevWatermark, DefaultConfig )
class DEVWATERMARK_API UDevWatermarkSettings : public UObject
{
	GENERATED_BODY()

public:
	/** UMG widget class to use for dev notice. */
	UPROPERTY(Config, EditAnywhere, Category = "UMG")
	TSubclassOf<class UDevWatermarkWidget> WidgetClass;

	UPROPERTY(Config, EditAnywhere, Category = "UMG")
	FSlateFontInfo Font;
	
	UPROPERTY(Config, EditAnywhere, Category = "UMG")
	FLinearColor Color = FLinearColor(0.8f, 0.8f, 0.8f, 0.15f);

	UPROPERTY(Config, EditAnywhere, Category = "UMG", meta = (ClampMin = 0, ClampMax = 25))
	int16 Num = 10;

	UPROPERTY(Config, EditAnywhere, Category = "UMG", meta = (ClampMin = 0.0, ClampMax = 60.0))
	float UpdateTime = 3.0f;
	
	UPROPERTY(Config, EditAnywhere, Category = "UMG", meta = (ClampMin = 0.0, ClampMax = 100.0))
	float ClipX = 0.0f;
	
	UPROPERTY(Config, EditAnywhere, Category = "UMG", meta = (ClampMin = 0.0, ClampMax = 100.0))
	float ClipY = 0.0f;
};
