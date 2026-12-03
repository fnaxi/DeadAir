// CopyRight © Dead Air Game. All Rights Reserved.


#include "DebugTabBase.h"

#include "ImGuiModule.h"
#include "imgui_internal.h"
#include "DeadAir/Player/DA_PlayerController.h"
#include "DebugGUI/DebugGUIUtils.h"
#include "Engine/Console.h"
#include "Player/DA_Character.h"

UDebugTabBase::UDebugTabBase()
{
	TabName = TEXT("Untitled");
}

void UDebugTabBase::OnInitialize()
{
	Player = Cast<ADA_Character>(GetPlayerPawn());
	if (Player.IsValid())
	{
		Controller = Cast<ADA_PlayerController>(Player->GetController());
	}
}

void UDebugTabBase::OnDraw()
{
	ImGui::Dummy(ImVec2(0.0f, 2.5f));
}

void UDebugTabBase::OnTick()
{
}

void UDebugTabBase::DrawDebugMessage(const TCHAR* Text, FColor Color, float DisplayTime)
{
	if (!GEngine) return;
	GEngine->AddOnScreenDebugMessage(-1, DisplayTime, Color, Text);
}

void UDebugTabBase::ExecuteCommand(const TCHAR* Cmd) const
{
	if (GetWorld() && GetWorld()->GetGameViewport())
	{
		if (UConsole* ViewportConsole = GetWorld()->GetGameViewport()->ViewportConsole)
		{
			ViewportConsole->ConsoleCommand(Cmd);
		}
	}
}

void UDebugTabBase::SwitchToGameInput() const
{
	if (Controller.IsValid())
	{
		Controller->SetInputMode(FInputModeGameOnly());
	}
	FImGuiModule::Get().SetInputMode(false);
}

void UDebugTabBase::SwitchToDebugGUI() const
{
	if (Controller.IsValid())
	{
		Controller->SetInputMode(FInputModeUIOnly());
	}
	FImGuiModule::Get().SetInputMode(true);
}

void UDebugTabBase::BeginSection(const char* Name)
{
	ImGui::BeginGroup();

	const ImVec2 ItemSpacing = ImGui::GetStyle().ItemSpacing;
	ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0.0f, 0.0f));
	ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0.0f, 0.0f));

	const ImVec2 NameSize = ImGui::CalcTextSize(Name, nullptr, true);
	ImGui::Dummy(ImVec2(0.0f, NameSize.y + (ItemSpacing.y * 1.5f)));

	ImGui::Dummy(ImVec2(ItemSpacing.x * 1.5f, 0.0f));
	ImGui::SameLine();

	ImGui::BeginGroup();
	ImGui::PopStyleVar(2);
	
	if (ImGuiStorage* Storage = ImGui::GetStateStorage())
	{
		const ImGuiID Id = ImGui::GetID(Name);
		Storage->SetFloat(Id + 1, NameSize.x);
		Storage->SetFloat(Id + 2, NameSize.y);
	}
}

void UDebugTabBase::EndSection(const char* Name)
{
	const ImGuiStorage* Storage = ImGui::GetStateStorage();
	check(Storage != nullptr);
	
	const ImGuiID Id = ImGui::GetID(Name);

	const float NameW = Storage->GetFloat(Id + 1);
	const float NameH = Storage->GetFloat(Id + 2);

	constexpr float TitlePadding = 8.0f;
	ImGui::Dummy(ImVec2(NameW + TitlePadding, 0.0f));

	const ImVec2 ItemSpacing = ImGui::GetStyle().ItemSpacing;

	ImGui::Dummy(ImVec2(0.0f, ItemSpacing.y));
	ImGui::EndGroup();

	ImGui::SameLine();
	ImGui::Dummy(ImVec2(ItemSpacing.x * 1.5f, 0.0f));

	ImGui::EndGroup();

	const ImVec2 Min = ImGui::GetItemRectMin();
	const ImVec2 Max = ImGui::GetItemRectMax();

	const float TopBorderY = Min.y + (NameH * 0.5f);
	float Rounding = ImGui::GetStyle().FrameRounding;
	{
		const float MaxRounding = ImMin((Max.x - Min.x) * 0.5f, (Max.y - TopBorderY) * 0.5f);
		Rounding = ImMin(Rounding, MaxRounding);
	}
	
	float GapStartX = ImMax(Min.x + 12.0f, Min.x + Rounding + 4.0f);
	float TextStartX = GapStartX + TitlePadding;
	float GapEndX = TextStartX + NameW + TitlePadding;

	if (ImDrawList* DrawList = ImGui::GetWindowDrawList())
	{
		DrawList->PathClear();

		DrawList->PathLineTo(ImVec2(GapStartX, TopBorderY));
		DrawList->PathArcTo(ImVec2(Min.x + Rounding, TopBorderY + Rounding), Rounding, IM_PI * 1.5f, IM_PI);
		DrawList->PathArcTo(ImVec2(Min.x + Rounding, Max.y - Rounding), Rounding, IM_PI, IM_PI * 0.5f);
		DrawList->PathArcTo(ImVec2(Max.x - Rounding, Max.y - Rounding), Rounding, IM_PI * 0.5f, 0.0f);
		DrawList->PathArcTo(ImVec2(Max.x - Rounding, TopBorderY + Rounding), Rounding, 0.0f, -IM_PI * 0.5f);
		DrawList->PathLineTo(ImVec2(GapEndX, TopBorderY));

		DrawList->PathStroke( ImGui::GetColorU32(ImGuiCol_Border), ImDrawFlags_None, 1.0f );

		DrawList->AddText(ImVec2(TextStartX, Min.y), ImGui::GetColorU32(ImGuiCol_Text), Name);
	}
}

APawn* UDebugTabBase::GetPlayerPawn() const
{
	const UWorld* World = GetWorld();
	if (!World) return nullptr;
	
	const APlayerController* PlayerController = World->GetFirstPlayerController();
	if (!PlayerController) return nullptr;

	return PlayerController->GetPawn();
}

