// CopyRight © Dead Air Game. All Rights Reserved.


#include "ToolSettingsDebugTab.h"

#include <imgui.h>

UToolSettingsDebugTab::UToolSettingsDebugTab()
{
	TabName = TEXT("Tool Settings");
}

void UToolSettingsDebugTab::OnInitialize()
{
	Super::OnInitialize();
}

void UToolSettingsDebugTab::OnDraw()
{
	Super::OnDraw();
	
	BEGIN_SECTION("Tool settings")
	{
		ImGui::SliderFloat("Transparency", &Transparency, 0.25f, 1.0f);
		
		ImGuiStyle& Style = ImGui::GetStyle();
		Style.Alpha = Transparency;
	}
	END_SECTION()
}

void UToolSettingsDebugTab::OnTick()
{
	Super::OnTick();
}

