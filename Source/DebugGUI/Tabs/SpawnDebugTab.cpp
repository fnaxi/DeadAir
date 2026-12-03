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


	/*int32 i = 0;
	for (const FAssetData& Asset : ItemDefinitionAssets)
	{
		int32 Count = 0;
		if (ImGui::InputInt(IMTEXT(FString::Printf(TEXT("+##Item%d"), i)), &Count))
		{
		}
		ImGui::SameLine();
		if (ImGui::Button(IMTEXT(FString::Printf(TEXT("-##Item%d"), i))))
		{
			if (Count!=0)
			{
				Count--;
			}
		}
		ImGui::SameLine();
		if (ImGui::Button(IMTEXT(FString::Printf(TEXT("+##Item%d"), i))))
		{
		}
		i++;
	}*/

	int32 i = 0;
	for (const FAssetData& Asset : ItemDefinitionAssets)
	{
		if (ImGui::Button(IMTEXT(FString::Printf(TEXT("Spawn##Item%d"), i))))
		{
			UDA_InventoryItemDefinition* ItemDefinition = Cast<UDA_InventoryItemDefinition>(Asset.GetAsset());
			if (ensure(ItemDefinition))
			{
				Inventory->AddNewItem(ItemDefinition);
			}
		}
		ImGui::SameLine();
		ImGui::Text(IMTEXT(Asset.AssetName.ToString()));
		
		i++;
	}
}

void USpawnDebugTab::OnTick()
{
	Super::OnTick();
}

