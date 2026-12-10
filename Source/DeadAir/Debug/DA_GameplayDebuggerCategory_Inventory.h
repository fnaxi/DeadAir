// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

#if WITH_GAMEPLAY_DEBUGGER

#include "GameplayDebuggerCategory.h"

/**
 * 
 */
class DEADAIR_API FDA_GameplayDebuggerCategory_Inventory : public FGameplayDebuggerCategory
{
public:
	FDA_GameplayDebuggerCategory_Inventory();

	virtual void CollectData(APlayerController* OwnerPC, AActor* DebugActor) override;
	virtual void DrawData(APlayerController* OwnerPC, FGameplayDebuggerCanvasContext& CanvasContext) override;

	static TSharedRef<FGameplayDebuggerCategory> MakeInstance();

private:
	struct FRepData
	{
		struct FInventoryItemDebugEntry
		{
			FString ItemName;
			FString StartCoordinates;
			FString DefinitionName;
			FString DefinitionSize;
			bool bIsInGrid = false;

			void Serialize(FArchive& Ar);
		};

		FString OwnerName;
		bool bHasInventoryComponent = false;
		TArray<FInventoryItemDebugEntry> Items;

		void Serialize(FArchive& Ar);
	};

	FRepData DataPack;
};

#endif
