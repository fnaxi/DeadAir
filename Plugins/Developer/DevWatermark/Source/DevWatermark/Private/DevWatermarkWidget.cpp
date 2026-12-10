// CopyRight © Dead Air Game. All Rights Reserved.


#include "DevWatermarkWidget.h"

#include "DevWatermark.h"
#include "DevWatermarkSettings.h"
#include "Components/TextBlock.h"
#include "Fonts/FontMeasure.h"
#include "GameFramework/PlayerState.h"

void UDevWatermarkWidget::NativeConstruct()
{
	Super::NativeConstruct();

	Settings = GetMutableDefault<UDevWatermarkSettings>();
	if (Settings.IsValid())
	{
		WatermarkPositions.SetNum(Settings->Num);

		UpdateWatermarkSize(GetWatermarkText());
		
		InitialWatermarkTimer = TakeWidget()->RegisterActiveTimer(0.1f, FWidgetActiveTimerDelegate::CreateUObject(this, &UDevWatermarkWidget::SetInitialWatermarkPositions));
		WatermarkTimer = TakeWidget()->RegisterActiveTimer(Settings->UpdateTime, FWidgetActiveTimerDelegate::CreateUObject(this, &UDevWatermarkWidget::UpdateWatermarkPositions));
	}

	if (BuildName)
	{
		if (const FDevWatermarkModule* WatermarkModule = FModuleManager::Get().GetModulePtr<FDevWatermarkModule>(TEXT("DevWatermark")))
		{
			const FString Name = WatermarkModule->GetBuildName();
			if (Settings.IsValid() && (Settings->BuildNameBehavior == EDevWatermarkBuildNameBehavior::AlwaysShowWorkInProgress ||
				WITH_EDITOR && Settings->BuildNameBehavior == EDevWatermarkBuildNameBehavior::ShowWorkInProgressOnlyInEditor))
			{
				BuildName->SetText(FText::FromString(Settings->WorkInProgressText));
			}
			else
			{
				BuildName->SetText( FText::FromString(Name) );
			}
		}
	}
	
	OnViewportResizedHandle = FViewport::ViewportResizedEvent.AddUObject(this, &UDevWatermarkWidget::OnViewportResized);
}

void UDevWatermarkWidget::NativeDestruct()
{
	TakeWidget()->UnRegisterActiveTimer(WatermarkTimer.ToSharedRef());
	
	FViewport::ViewportResizedEvent.Remove(OnViewportResizedHandle);
	
	Super::NativeDestruct();
}

int32 UDevWatermarkWidget::NativePaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect,
										FSlateWindowElementList& OutDrawElements, int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const
{
	const int32 LayerID = Super::NativePaint(Args, AllottedGeometry, MyCullingRect, OutDrawElements, LayerId, InWidgetStyle, bParentEnabled);
	if (!Settings.Get()) return LayerID + 1;
	
	for (int32 i = 0; i < WatermarkPositions.Num(); ++i)
	{
		if (!WatermarkPositions.IsValidIndex(i))
		{
			UE_LOG(LogDevWatermark, Error, TEXT("Watermark with %i index is invalid!"), i)
			continue;
		}
		
		FPaintGeometry PaintGeometry = AllottedGeometry.ToPaintGeometry(WatermarkSize, FSlateLayoutTransform(WatermarkPositions[i]));
		FSlateDrawElement::MakeText(OutDrawElements, LayerId, PaintGeometry, GetWatermarkText(), Settings->Font, ESlateDrawEffect::None, Settings->Color);
	}
	
	return LayerID + 1;
}

EActiveTimerReturnType UDevWatermarkWidget::SetInitialWatermarkPositions(double InCurrentTime, float InDeltaTime)
{
	// FIXME: This is bad, but I'm not sure to what delegate we can subscribe here 
	if (GetWorld()->GetFirstPlayerController() && GetCachedGeometry().GetLocalSize() != 0.0f)
	{
		UpdateWatermarkSize(GetWatermarkText());
		UpdateWatermarkPositions(0.0, 0.0f);
		bWatermarksAreSet = true;
		
		return EActiveTimerReturnType::Stop;
	}
	return EActiveTimerReturnType::Continue;
}

EActiveTimerReturnType UDevWatermarkWidget::UpdateWatermarkPositions(double InCurrentTime, float InDeltaTime)
{
	if (!Settings.Get()) return EActiveTimerReturnType::Continue;

	for (int32 i = 0; i < Settings->Num; ++i)
	{
		int32 Attempts = 0;
		FVector2D NewPosition;
		
		constexpr int32 MaxAttempts = 8;
		while (Attempts < MaxAttempts)
		{ 
			Attempts++;
			NewPosition = GenerateNewWatermarkPosition( GetCachedGeometry().GetLocalSize() );
			
			if (!IsWatermarkOverlaps(NewPosition))
			{
				WatermarkPositions[i] = NewPosition;
				break;
			}
		}

		if (Attempts >= MaxAttempts)
		{
			WatermarkPositions[i] = NewPosition;
			UE_LOG(LogDevWatermark, Warning, TEXT("Attempts exceeded for watermark %d; position may overlap"), i);
		}

		UE_LOG(LogDevWatermark, Verbose, TEXT("Updated watermark %i with position (%i attempts): X[%.0f] Y[%.0f]"), i, Attempts,  NewPosition.X, NewPosition.Y);
	}

	return EActiveTimerReturnType::Continue;
}

FVector2D UDevWatermarkWidget::GenerateNewWatermarkPosition(const FVector2D CanvasSize) const
{
	if (!Settings.Get()) return FVector2D();
	
	const float RandX = FMath::FRandRange(Settings->ClipX, CanvasSize.X - Settings->ClipX - WatermarkSize.X);
	const float RandY = FMath::FRandRange(Settings->ClipY, CanvasSize.Y - Settings->ClipY - WatermarkSize.Y);
	
	return FVector2D(RandX, RandY);
}

bool UDevWatermarkWidget::IsWatermarkOverlaps(FVector2D Position) const
{
	if (!Settings.Get()) return false;
	
	for (int32 j = 0; j < Settings->Num; ++j)
	{
		const FVector2D OtherPos = WatermarkPositions[j];
		
		const bool bXAxisOverlap = Position.X < OtherPos.X + WatermarkSize.X && Position.X + WatermarkSize.X > OtherPos.X;
		const bool bYAxisOverlap = Position.Y < OtherPos.Y + WatermarkSize.Y && Position.Y + WatermarkSize.Y > OtherPos.Y;

		if (bXAxisOverlap && bYAxisOverlap)
		{
			return true;
		}
	}
	
	return false;
}

FString UDevWatermarkWidget::GetWatermarkText() const
{
	if (Settings.IsValid() && Settings->bDebuggingWatermark)
	{
		return Settings->DebugWatermarkText;
	}
	else
	{
		const UWorld* World = GetWorld();
		if (!World) return TEXT("invalid_id");
	
		const APlayerController* PlayerController = World->GetFirstPlayerController();
		if (!PlayerController || !PlayerController->PlayerState) return TEXT("invalid_id");

		const FString UserID = PlayerController->PlayerState->GetPlayerName();
		const FString UserName = FPlatformProcess::UserName();
		const FString WatermarkText = FString::Printf(TEXT("%s/%s"), *UserName, *UserID);

		return WatermarkText;
	}
}

void UDevWatermarkWidget::UpdateWatermarkSize(const FString& Text)
{
	if (const FSlateRenderer* Renderer = FSlateApplication::Get().GetRenderer())
	{
		const TSharedPtr<FSlateFontMeasure> FontMeasure = Renderer->GetFontMeasureService();
		if (FontMeasure.IsValid())
		{
			WatermarkSize = FontMeasure->Measure(Text, Settings->Font);
		}
	}
}

void UDevWatermarkWidget::OnViewportResized(FViewport* Viewport, uint32 Unused)
{
	if (!bWatermarksAreSet) return;
	
	UpdateWatermarkPositions(0.0f, 0.0f);
}

