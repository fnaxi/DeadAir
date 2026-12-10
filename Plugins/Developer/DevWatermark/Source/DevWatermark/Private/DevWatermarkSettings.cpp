// CopyRight © Dead Air Game. All Rights Reserved.


#include "DevWatermarkSettings.h"

#include "Engine/Font.h"

UDevWatermarkSettings::UDevWatermarkSettings()
{
	UFont* RobotoFont = LoadObject<UFont>(nullptr, TEXT("/Engine/EngineFonts/Roboto.Roboto"));

	Font = FSlateFontInfo(RobotoFont, 22.f, FName(TEXT("Regular")));
	Font.OutlineSettings.OutlineSize = 2;
	Font.OutlineSettings.OutlineColor = FLinearColor(0.f, 0.f, 0.f, 0.4f);
	Font.OutlineSettings.bApplyOutlineToDropShadows = true;
}

