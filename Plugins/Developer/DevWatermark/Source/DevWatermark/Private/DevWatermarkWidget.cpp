// CopyRight © Dead Air Game. All Rights Reserved.


#include "DevWatermarkWidget.h"

#include "DevWatermark.h"
#include "DevWatermarkSettings.h"
#include "Components/TextBlock.h"
#include "Fonts/FontMeasure.h"

#if DEV_WATERMARK_USING_STEAM
	#include "OnlineSubsystem.h"
	#include "Interfaces/OnlineIdentityInterface.h"
#else
	#include "GameFramework/PlayerState.h"
#endif

void UDevWatermarkWidget::NativeConstruct()
{
	Super::NativeConstruct();

	SetVisibility(ESlateVisibility::HitTestInvisible);

	Settings = GetMutableDefault<UDevWatermarkSettings>();
	if (Settings.IsValid())
	{
		WatermarkPositions.SetNum(Settings->Num);

#if DEV_WATERMARK_USING_STEAM
		SteamID = GetSteamID();
#endif
		
		UpdateWatermarkSize(GetWatermarkText());
		
		InitialWatermarkTimer = TakeWidget()->RegisterActiveTimer(0.1f, FWidgetActiveTimerDelegate::CreateUObject(this, &UDevWatermarkWidget::SetInitialWatermarkPositions));
		WatermarkTimer = TakeWidget()->RegisterActiveTimer(Settings->UpdateTime, FWidgetActiveTimerDelegate::CreateUObject(this, &UDevWatermarkWidget::UpdateWatermarkPositions));
	}
	
	if (BuildName)
	{
		if (Settings.IsValid() && Settings->BuildNameBehavior != EDevWatermarkBuildNameMode::HideInEditor)
		{
			BuildName->SetText( FText::FromString(GetBuildName()) );
			BuildName->SetVisibility(ESlateVisibility::HitTestInvisible);
		}
		else
		{
			BuildName->SetVisibility(ESlateVisibility::Hidden);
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
		if (!WatermarkPositions.IsValidIndex(i)) continue;
		
		FPaintGeometry WatermarkGeometry = AllottedGeometry.ToPaintGeometry(WatermarkSize, FSlateLayoutTransform(WatermarkPositions[i]));
		FSlateDrawElement::MakeText(OutDrawElements, LayerId, WatermarkGeometry, GetWatermarkText(), Settings->Font, ESlateDrawEffect::None, Settings->Color);
	}
	
	return LayerID + 1;
}

EActiveTimerReturnType UDevWatermarkWidget::SetInitialWatermarkPositions(double InCurrentTime, float InDeltaTime)
{
	// FIXME: This is bad, but I'm not sure to which delegate we can subscribe here 
	if (GetWorld()->GetFirstPlayerController() && GetCachedGeometry().GetLocalSize() != 0.0f)
	{
		UpdateWatermarkSize(GetWatermarkText());
		UpdateWatermarkPositions(0, 0.f);
		bWatermarksAreSet = true;
		
		return EActiveTimerReturnType::Stop;
	}
	return EActiveTimerReturnType::Continue;
}

EActiveTimerReturnType UDevWatermarkWidget::UpdateWatermarkPositions(double InCurrentTime, float InDeltaTime)
{
	for (int32 i = 0; i < Settings->Num; ++i)
	{
		int32 Attempts = 0;
		FVector2D NewPosition;
		
		constexpr int32 MaxAttempts = 10;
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

		UE_LOG(LogDevWatermark, Verbose, TEXT("Updated watermark %i with position (%i attempts): %s"), i, Attempts, *NewPosition.ToString());
	}

	return EActiveTimerReturnType::Continue;
}

FVector2D UDevWatermarkWidget::GenerateNewWatermarkPosition(const FVector2D CanvasSize) const
{
	const float RandX = FMath::FRandRange(Settings->ClipX, CanvasSize.X - Settings->ClipX - WatermarkSize.X);
	const float RandY = FMath::FRandRange(Settings->ClipY, CanvasSize.Y - Settings->ClipY - WatermarkSize.Y);
	
	return FVector2D(RandX, RandY);
}

bool UDevWatermarkWidget::IsWatermarkOverlaps(FVector2D Position) const
{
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

#if DEV_WATERMARK_USING_STEAM
FString UDevWatermarkWidget::GetSteamID()
{
#if WITH_EDITOR
	if (GIsEditor) return TEXT("PIE Session");
#endif

	const IOnlineSubsystem* OnlineSubsystem = IOnlineSubsystem::Get(STEAM_SUBSYSTEM);
	if (!OnlineSubsystem)
	{
		UE_LOG(LogDevWatermark, Fatal, TEXT("Steam must be running in the background to launch the build!"));
		return TEXT("");
	}

	const IOnlineIdentityPtr Identity = OnlineSubsystem->GetIdentityInterface();
	if (!Identity.IsValid())
	{
		UE_LOG(LogTemp, Fatal, TEXT("Steam identity service is unavailable! Please ensure Steam is running."));
		return TEXT("");
	}

	TSharedPtr<const FUniqueNetId> UserId = Identity->GetUniquePlayerId(0);
	if (!UserId.IsValid())
	{
		UE_LOG(LogTemp, Fatal, TEXT("Could not retrieve Steam ID! Please log into Steam and restart the build."));
		return TEXT("");
	}

	return FString::Printf(TEXT("%s/%s"), FPlatformProcess::UserName(), *UserId->ToString());
}
#endif

FString UDevWatermarkWidget::GetWatermarkText() const
{
#if DEV_WATERMARK_USING_STEAM
	const FString Timestamp = FDateTime::UtcNow().ToIso8601();
	const FString WatermarkText = FString::Printf(TEXT("%s\n%s\nNot for public distribution"), *SteamID, *Timestamp);

	return WatermarkText;
#else
	const UWorld* World = GetWorld();
	check(World);
	
	const APlayerController* PlayerController = World->GetFirstPlayerController();
	
	const FString UserID = (PlayerController && PlayerController->PlayerState) ? PlayerController->PlayerState->GetPlayerName() : TEXT("??");
	const FString UserName = FPlatformProcess::UserName();
	const FString WatermarkText = FString::Printf(TEXT("%s/%s"), *UserName, *UserID);

	return WatermarkText;
#endif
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
	
	UpdateWatermarkPositions(0, 0.f);
}

FString UDevWatermarkWidget::GetBuildName() const
{
	const FDevWatermarkModule* WatermarkModule = FModuleManager::Get().GetModulePtr<FDevWatermarkModule>(TEXT("DevWatermark"));

	if (Settings->BuildNameBehavior == EDevWatermarkBuildNameMode::ShowWorkInProgress ||
		(WITH_EDITOR && Settings->BuildNameBehavior == EDevWatermarkBuildNameMode::ShowWorkInProgressInEditor))
	{
		return Settings->WorkInProgressText;
	}
	else
	{
		return WatermarkModule->GetBuildName();
	}
}

