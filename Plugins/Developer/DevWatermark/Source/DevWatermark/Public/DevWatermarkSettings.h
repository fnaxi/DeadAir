// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "DevWatermarkSettings.generated.h"

UENUM()
enum class EDevWatermarkBuildNameBehavior
{
	Default,
	AlwaysShowWorkInProgress,
	ShowWorkInProgressOnlyInEditor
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
	UPROPERTY(Config, EditAnywhere, Category = "UMG")
	TSubclassOf<class UDevWatermarkWidget> WidgetClass;

	UPROPERTY(Config, EditAnywhere, Category = "UMG")
	FSlateFontInfo Font;
	
	UPROPERTY(Config, EditAnywhere, Category = "UMG")
	FLinearColor Color = FLinearColor(1.f, 1.f, 1.f, 0.2f);

	UPROPERTY(Config, EditAnywhere, Category = "UMG", meta = (ClampMin = 0, ClampMax = 20))
	int16 Num = 9;

	UPROPERTY(Config, EditAnywhere, Category = "UMG", meta = (ClampMin = 0.0, ClampMax = 60.0))
	float UpdateTime = 3.f;
	
	UPROPERTY(Config, EditAnywhere, Category = "UMG", meta = (ClampMin = 0.0, ClampMax = 128.0))
	float ClipX = 16.f;
	
	UPROPERTY(Config, EditAnywhere, Category = "UMG", meta = (ClampMin = 0.0, ClampMax = 128.0))
	float ClipY = 16.f;

	UPROPERTY(Config, EditAnywhere, Category = "Misc")
	FString WorkInProgressText = TEXT("Work in Progress. Subject to change");

	UPROPERTY(Config, EditAnywhere, Category = "Misc")
	EDevWatermarkBuildNameBehavior BuildNameBehavior = EDevWatermarkBuildNameBehavior::ShowWorkInProgressOnlyInEditor;
	
	UPROPERTY(Config, EditAnywhere, Category = "Debug")
	bool bDebuggingWatermark = false;

	UPROPERTY(Config, EditAnywhere, Category = "Debug")
	FString DebugWatermarkText = TEXT("user/DESKTOP-1234567-1234");
};
