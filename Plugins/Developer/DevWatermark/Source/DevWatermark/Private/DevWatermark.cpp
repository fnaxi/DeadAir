// CopyRight © Dead Air Game. All Rights Reserved.


#include "DevWatermark.h"

#include "Modules/ModuleManager.h"
#include "Widgets/SWindow.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/SOverlay.h"
#include "Blueprint/UserWidget.h"
#include "ISettingsModule.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "DevWatermarkSettings.h"
#include "DevWatermarkWidget.h"

DEFINE_LOG_CATEGORY(LogDevWatermark)

// NOTE: IMGUI_WIDGET_Z_ORDER is 10,000 in UnrealImGui/Source/ImGui/Private/ImGuiModuleManager.cpp
#define DEV_WATERMARK_ZORDER 9999

void FDevWatermarkModule::StartupModule()
{
	if (ISettingsModule* SettingsModule = FModuleManager::GetModulePtr<ISettingsModule>("Settings"))
	{
		SettingsModule->RegisterSettings(TEXT("Project"), TEXT("Plugins"), TEXT("Dev Watermark"),
		                                 FText::FromString(TEXT("Dev Watermark")),
		                                 FText::FromString(TEXT("Settings for Dev Watermark plugin")), GetMutableDefault<UDevWatermarkSettings>());
	}
	
	OnViewportCreated = UGameViewportClient::OnViewportCreated().AddRaw(this, &FDevWatermarkModule::CreateDevWatermark);
}

void FDevWatermarkModule::ShutdownModule()
{
	if (ISettingsModule* SettingsModule = FModuleManager::GetModulePtr<ISettingsModule>("Settings"))
	{
		SettingsModule->UnregisterSettings(TEXT("Project"), TEXT("Plugins"), TEXT("Dev Watermark"));
	}

	UGameViewportClient::OnViewportCreated().Remove(OnViewportCreated);

	if (GEngine && GEngine->GameViewport && DevNoticeWidget.IsValid())
	{
		GEngine->GameViewport->RemoveViewportWidgetContent(DevNoticeWidget.ToSharedRef());
		DevNoticeWidget.Reset();
	}
}

void FDevWatermarkModule::SetBuildName(const FString& InBuildName)
{
	BuildName = InBuildName;
	UE_LOG(LogDevWatermark, Display, TEXT("Build name: %s"), *BuildName);
}

void FDevWatermarkModule::CreateDevWatermark()
{
	check(GEngine && GEngine->GameViewport);
	
	const UDevWatermarkSettings* Settings = GetDefault<UDevWatermarkSettings>();
	check(Settings);

	UWorld* World = GEngine->GetCurrentPlayWorld();
	if (World && Settings->WidgetClass)
	{
		UDevWatermarkWidget* DevNoticeUserWidget = CreateWidget<UDevWatermarkWidget>(World, Settings->WidgetClass);

		DevNoticeWidget = DevNoticeUserWidget->TakeWidget();
		if (!DevNoticeWidget)
		{
			UE_LOG(LogDevWatermark, Fatal, TEXT("Failed to create dev watermark widget!"))
		}
			
		GEngine->GameViewport->AddViewportWidgetContent(DevNoticeWidget.ToSharedRef(), DEV_WATERMARK_ZORDER);
	}
	else
	{
#if WITH_EDITOR
		UE_LOG(LogDevWatermark, Error, TEXT("No watermark widget class selected in project settings!"));
#else
		UE_LOG(LogDevWatermark, Fatal, TEXT("No watermark widget class selected in project settings!"));
#endif
	}
}

IMPLEMENT_MODULE(FDevWatermarkModule, DevWatermark)

