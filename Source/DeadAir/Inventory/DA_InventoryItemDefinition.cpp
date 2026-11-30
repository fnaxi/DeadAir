// CopyRight © Dead Air Game. All Rights Reserved.


#include "Inventory/DA_InventoryItemDefinition.h"

const UDA_InventoryItemFragment* UDA_InventoryItemDefinition::FindFragmentByClass(const TSubclassOf<UDA_InventoryItemFragment>& FragmentClass) const
{
	if (FragmentClass != nullptr)
	{
		for (const UDA_InventoryItemFragment* Fragment : Fragments)
		{
			if (Fragment && Fragment->IsA(FragmentClass))
			{
				return Fragment;
			}
		}
	}

	return nullptr;
}

const UDA_InventoryItemFragment* UDA_InventoryFunctionLibrary::FindItemDefinitionFragment(const TSubclassOf<UDA_InventoryItemDefinition> ItemDef,
                                                                                           const TSubclassOf<UDA_InventoryItemFragment> FragmentClass)
{
	if( (ItemDef != nullptr) && (FragmentClass != nullptr) )
	{
		return GetDefault<UDA_InventoryItemDefinition>(ItemDef)->FindFragmentByClass(FragmentClass);
	}
	return nullptr;
}

