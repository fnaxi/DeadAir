// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "DevWatermarkSettings.generated.h"

UENUM()
enum class EDevWatermarkBuildNameMode
{
	AlwaysShow,
	HideInEditor,
	ShowWorkInProgress,
	ShowWorkInProgressInEditor
};

/**
 * 
 */
UCLASS( Config = DevWatermark, DefaultConfig )
class DEVWATERMARK_API UDevWatermarkSettings : public UObject
{
	GENERATED_BODY()

public:
	UDevWatermarkSettings();

	/** UMG widget class to use for dev notice. */
	UPROPERTY(Config, EditAnywhere, Category = "Watermark")
	TSubclassOf<class UDevWatermarkWidget> WidgetClass;
	
	UPROPERTY(Config, EditAnywhere, Category = "Watermark")
	FSlateFontInfo Font;
	
	UPROPERTY(Config, EditAnywhere, Category = "Watermark")
	FLinearColor Color = FLinearColor(1.f, 1.f, 1.f, 0.125f);

	UPROPERTY(Config, EditAnywhere, Category = "Watermark", meta = (ClampMin=1, ClampMax=20))
	int16 Num = 9;

	UPROPERTY(Config, EditAnywhere, Category = "Watermark", meta = (ClampMin=0.1, ClampMax=60))
	float UpdateTime = 3.f;
	
	UPROPERTY(Config, EditAnywhere, Category = "Watermark", meta = (ClampMin=0, ClampMax=256))
	float ClipX = 128.f;
	
	UPROPERTY(Config, EditAnywhere, Category = "Watermark", meta = (ClampMin=0, ClampMax=256))
	float ClipY = 96.f;
	
	UPROPERTY(Config, EditAnywhere, Category = "Build Name")
	EDevWatermarkBuildNameMode BuildNameBehavior = EDevWatermarkBuildNameMode::HideInEditor;

	UPROPERTY(Config, EditAnywhere, Category = "Build Name")
	FString WorkInProgressText = TEXT("Work in Progress. Subject to change");
};
