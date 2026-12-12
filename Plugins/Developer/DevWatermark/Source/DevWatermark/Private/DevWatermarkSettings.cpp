// CopyRight © Dead Air Game. All Rights Reserved.


#include "DevWatermarkSettings.h"

#include "DevWatermarkWidget.h"
#include "Engine/Font.h"

UDevWatermarkSettings::UDevWatermarkSettings()
{
	WidgetClass = UDevWatermarkWidget::StaticClass();
	
	const UFont* RobotoFont = LoadObject<UFont>(nullptr, TEXT("/Engine/EngineFonts/Roboto.Roboto"));

	Font = FSlateFontInfo(RobotoFont, 18.f, FName(TEXT("Regular")));
	Font.OutlineSettings.OutlineSize = 2;
	Font.OutlineSettings.OutlineColor = FLinearColor(0.f, 0.f, 0.f, 0.375f);
	Font.OutlineSettings.bSeparateFillAlpha = true;
	Font.OutlineSettings.bApplyOutlineToDropShadows = true;
}

