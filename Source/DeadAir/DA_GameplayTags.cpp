// Copyright Epic Games, Inc. All Rights Reserved.


#include "DA_GameplayTags.h"

#include "DA_LogChannels.h"
#include "Engine/EngineTypes.h"
#include "GameplayTagsManager.h"

namespace DeadAirGameplayTags
{
	UE_DEFINE_GAMEPLAY_TAG(Layer_Game,				"UI.Layer.Game");
	UE_DEFINE_GAMEPLAY_TAG(Layer_GameMenu,			"UI.Layer.GameMenu");
	UE_DEFINE_GAMEPLAY_TAG(Layer_Menu,				"UI.Layer.Menu");
	UE_DEFINE_GAMEPLAY_TAG(Layer_Modal,				"UI.Layer.Modal");
	
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Move,			"InputTag.Move");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Look_Mouse,		"InputTag.Look.Mouse");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Look_Stick,		"InputTag.Look.Stick");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Jump,			"InputTag.Jump");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Interact,		"InputTag.Interact");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Crouch,			"InputTag.Crouch");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Inventory,		"InputTag.Inventory");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Weapon_Fire,	"InputTag.Weapon.Fire");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Weapon_Aim,		"InputTag.Weapon.Aim");
	UE_DEFINE_GAMEPLAY_TAG(InputTag_Weapon_Reload,	"InputTag.Weapon.Reload");
	
	UE_DEFINE_GAMEPLAY_TAG(Equipment_Primary,		"Equipment.Primary");
	UE_DEFINE_GAMEPLAY_TAG(Equipment_Secondary,		"Equipment.Secondary");
	UE_DEFINE_GAMEPLAY_TAG(Equipment_Additional,	"Equipment.Additional");
	UE_DEFINE_GAMEPLAY_TAG(Equipment_Knife,			"Equipment.Knife");
	UE_DEFINE_GAMEPLAY_TAG(Equipment_Grenade,		"Equipment.Grenade");
	UE_DEFINE_GAMEPLAY_TAG(Equipment_Device,		"Equipment.Device");
	UE_DEFINE_GAMEPLAY_TAG(Equipment_GasMask,		"Equipment.GasMask");
	UE_DEFINE_GAMEPLAY_TAG(Equipment_Outfit,		"Equipment.Outfit");
	UE_DEFINE_GAMEPLAY_TAG(Equipment_Backpack,		"Equipment.Backpack");
	
	FGameplayTag FindTagByString(const FString& TagString, bool bMatchPartialString)
	{
		const UGameplayTagsManager& Manager = UGameplayTagsManager::Get();
		FGameplayTag Tag = Manager.RequestGameplayTag(FName(*TagString), false);

		if (!Tag.IsValid() && bMatchPartialString)
		{
			FGameplayTagContainer AllTags;
			Manager.RequestAllGameplayTags(AllTags, true);

			for (const FGameplayTag& TestTag : AllTags)
			{
				if (TestTag.ToString().Contains(TagString))
				{
					UE_LOG(X_DeadAir, Display, TEXT("Could not find exact match for tag [%s] but found partial match on tag [%s]."), *TagString, *TestTag.ToString());
					Tag = TestTag;
					break;
				}
			}
		}

		return Tag;
	}
}

