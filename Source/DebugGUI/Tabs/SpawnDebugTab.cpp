// CopyRight © Dead Air Game. All Rights Reserved.


#include "SpawnDebugTab.h"

#include <imgui.h>

#include "AssetRegistry/AssetRegistryModule.h"
#include "AssetRegistry/IAssetRegistry.h"
#include "DebugGUI/DebugGUIUtils.h"
#include "Inventory/DA_InventoryComponent.h"
#include "Inventory/DA_InventoryItemDefinition.h"
#include "Player/DA_Character.h"

class FAssetRegistryModule;

USpawnDebugTab::USpawnDebugTab()
{
	TabName = TEXT("Spawn");
}

void USpawnDebugTab::OnInitialize()
{
	Super::OnInitialize();

	const FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>(TEXT("AssetRegistry"));
	const IAssetRegistry& AssetRegistry = AssetRegistryModule.Get();

	FARFilter Filter;
	Filter.ClassPaths.Add(UDA_InventoryItemDefinition::StaticClass()->GetClassPathName());
	Filter.bRecursiveClasses = true;

	AssetRegistry.GetAssets(Filter, ItemDefinitionAssets);

	if (Player.IsValid())
	{
		Inventory = Player.Get()->FindComponentByClass<UDA_InventoryComponent>();
	}
}

void USpawnDebugTab::OnDraw()
{
	Super::OnDraw();

	if (!Player.Get() || !Inventory.Get()) return;

	BEGIN_SECTION("Spawn Item in Inventory")
	{
		static char SearchFilter[128] = "";
		static TMap<FName, int32> Items;

		ImGui::SetNextItemWidth(300.0f);
		ImGui::InputText("##SearchFilter", SearchFilter, IM_ARRAYSIZE(SearchFilter));
		ImGui::Spacing();

		const float FooterHeight = ImGui::GetFrameHeightWithSpacing() + 8.0f;
		if (ImGui::BeginChild("ItemListRegion", ImVec2(300, -FooterHeight), false, 0))
		{
			FString FilterStr = UTF8_TO_TCHAR(SearchFilter);

			for (const FAssetData& Asset : ItemDefinitionAssets)
			{
				FString AssetNameStr = Asset.AssetName.ToString();
				if (!FilterStr.IsEmpty() && !AssetNameStr.Contains(FilterStr, ESearchCase::IgnoreCase))
				{
					continue;
				}

				int32& Count = Items.FindOrAdd(Asset.AssetName);
			
				ImGui::PushID(IMTEXT(AssetNameStr));

				ImGui::SetNextItemWidth(32.0f);
				if (ImGui::InputInt("##Count", &Count, 0, 0))
				{
					Count = FMath::Max(0, Count);
				}
				ImGui::SameLine(0.0f, 4.0f);
				if (ImGui::Button("-", ImVec2(24.0f, 0.0f)))
				{
					Count = FMath::Max(0, Count - 1);
				}
				ImGui::SameLine(0.0f, 4.0f);
				if (ImGui::Button("+", ImVec2(24.0f, 0.0f)))
				{
					Count++;
				}
				ImGui::SameLine(0.0f, 10.0f);
				ImGui::Text("%s", IMTEXT(AssetNameStr));

				ImGui::PopID();
			}
		}
		ImGui::EndChild();

		if (ImGui::Button("Spawn in Inventory"))
		{
			for (const FAssetData& Asset : ItemDefinitionAssets)
			{
				if (int32* CountPtr = Items.Find(Asset.AssetName); CountPtr && *CountPtr > 0)
				{
					UDA_InventoryItemDefinition* ItemDefinition = Cast<UDA_InventoryItemDefinition>(Asset.GetAsset());
					if (ensure(ItemDefinition))
					{
						for (int32 k = 0; k < *CountPtr; ++k)
						{
							Inventory->AddNewItem(ItemDefinition);
						}
					}
					*CountPtr = 0;
				}
			}
		}
	
		ImGui::SameLine();
		if (ImGui::Button("Spawn in World"))
		{
			// ...
		}

		if (ImGui::Button("Spawn weapons & ammo in Inventory"))
		{
			// ...
		}
	}
	END_SECTION()
}

void USpawnDebugTab::OnTick()
{
	Super::OnTick();
}

