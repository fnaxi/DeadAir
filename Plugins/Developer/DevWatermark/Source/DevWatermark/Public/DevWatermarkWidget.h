// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "Blueprint/UserWidget.h"
#include "DevWatermarkWidget.generated.h"

/**
 * 
 */
UCLASS( BlueprintType, Blueprintable, meta = (DontUseGenericSpawnObject = "True", DisableNativeTick) )
class DEVWATERMARK_API UDevWatermarkWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

protected:
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<class UTextBlock> BuildName;

	virtual int32 NativePaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect,
								FSlateWindowElementList& OutDrawElements, int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const override;

private:
	UPROPERTY()
	TWeakObjectPtr<class UDevWatermarkSettings> Settings;
	
	TArray<FVector2D> WatermarkPositions;
	TSharedPtr<FActiveTimerHandle> InitialWatermarkTimer;
	TSharedPtr<FActiveTimerHandle> WatermarkTimer;

	FVector2D WatermarkSize = FVector2D::ZeroVector;
	void UpdateWatermarkSize(const FString& Text);

	bool bWatermarksAreSet = false;
	EActiveTimerReturnType SetInitialWatermarkPositions(double InCurrentTime, float InDeltaTime);
	EActiveTimerReturnType UpdateWatermarkPositions(double InCurrentTime, float InDeltaTime);
	
	FVector2D GenerateNewWatermarkPosition(const FVector2D CanvasSize) const;
	bool IsWatermarkOverlaps(FVector2D Position) const;

#if DEV_WATERMARK_USING_STEAM
	FString SteamID;
	FString GetSteamID();
#endif
	
	FString GetWatermarkText() const;

	FDelegateHandle OnViewportResizedHandle;
	void OnViewportResized(FViewport* Viewport, uint32 Unused);

	FString GetBuildName() const;
};
