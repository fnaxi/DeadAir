// CopyRight © Dead Air Game. All Rights Reserved.


#include "DebugGUI.h"

#include "DebugGUIUtils.h"
#include "imgui.h"
#include "ImGuiModule.h"
#include "Tabs/DebugTabBase.h"
#include "Tabs/ToolSettingsDebugTab.h"

static TAutoConsoleVariable CVarShowDebugTool(
	TEXT("XShowDebugTool"),
	true,
	TEXT("Determines whether the debug tool window should be shown"),
	ECVF_Cheat
	);

// Sets default values
ADebugGUI::ADebugGUI()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void ADebugGUI::BeginPlay()
{
	Super::BeginPlay();

	if (GetWorld())
	{
		PlayerController = GetWorld()->GetFirstPlayerController();
		check(PlayerController.IsValid())
	}
	
	SetupImGuiStyle();
	FImGuiModule::Get().SetInputMode(false);

	AddDebugTab<UToolSettingsDebugTab>();
	
	for (TObjectPtr Tab : Tabs)
	{
		if (ensureMsgf(Tab, TEXT("The tab was not created properly!")))
		{
			Tab->OnInitialize();
		}
	}
}

// Called every frame
void ADebugGUI::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	const bool bInputMode = FImGuiModule::Get().IsInputMode();
	UpdateInputMode(bInputMode);

	if (CVarShowDebugTool.GetValueOnGameThread() && !FImGuiModule::Get().IsShowingDemo())
	{
		DrawGUI(bInputMode);

		for (TObjectPtr Tab : Tabs)
		{
			if (Tab)
			{
				Tab->OnTick();
			}
		}
	}
}

void ADebugGUI::DrawGUI(const bool& bInputMode)
{
	ImGui::SetNextWindowCollapsed(!bInputMode);

	static bool bInitialized = false;
	if (!bInitialized)
	{
		bInitialized = true;
		ImGui::SetNextWindowPos(ImVec2(25, 25));
		ImGui::SetNextWindowSize(ImVec2(870, 390));
	}
	
	ImGui::Begin(
		StringCast<ANSICHAR>(GetData(FString::Printf( TEXT("Debug GUI (Shift+X) (Application average %.3f ms/frame (%.1f FPS)###DebugGUI"),
			1000.0f / ImGui::GetIO().Framerate, ImGui::GetIO().Framerate))).Get(),
		nullptr, /*ImGuiWindowFlags_NoMove |*/ ImGuiWindowFlags_NoResize | /*ImGuiWindowFlags_AlwaysVerticalScrollbar |*/ ImGuiWindowFlags_NoSavedSettings);
	{
		ImGui::BeginTabBar("Main");
		
		for (const TObjectPtr Tab : Tabs)
		{
			if (Tab && ImGui::BeginTabItem(IMTEXT(Tab->GetTabName().ToString())))
			{
				Tab->OnDraw();
				ImGui::EndTabItem();
			}
		}
		
		ImGui::EndTabBar();
	}
	ImGui::End();
}

void ADebugGUI::UpdateInputMode(bool bInInputMode)
{
	if (PlayerController.Get() && bInInputMode != bLastInputMode)
	{
		bLastInputMode = bInInputMode;
		if (bInInputMode)
		{
			PlayerController->SetInputMode(FInputModeUIOnly());
		}
		else
		{
			PlayerController->SetInputMode(FInputModeGameOnly());
		}
	}
}

void ADebugGUI::SetupImGuiStyle()
{
	ImGui::StyleColorsDark();

	if (ImGuiStyle* Style = &ImGui::GetStyle())
	{
		Style->WindowRounding = 2.5f;
	}
	
	if (ImGuiIO* IO = &ImGui::GetIO())
	{
		IO->IniFilename = nullptr;
	}
}

