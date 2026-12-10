// CopyRight © Dead Air Game. All Rights Reserved.


#include "DA_GameplayDebuggerCategory_Inventory.h"

#if WITH_GAMEPLAY_DEBUGGER

#include "CanvasItem.h"
#include "Engine/Canvas.h"
#include "Inventory/DA_InventoryComponent.h"
#include "Inventory/DA_InventoryItem.h"

FDA_GameplayDebuggerCategory_Inventory::FDA_GameplayDebuggerCategory_Inventory()
{
	SetDataPackReplication<FRepData>(&DataPack);
}

void FDA_GameplayDebuggerCategory_Inventory::CollectData(APlayerController* OwnerPC, AActor* DebugActor)
{
	FGameplayDebuggerCategory::CollectData(OwnerPC, DebugActor);

	const AActor* TargetActor = DebugActor ? DebugActor : (OwnerPC ? OwnerPC->GetPawn() : nullptr);
	if (!IsValid(TargetActor)) return;

	DataPack = FRepData();
	DataPack.OwnerName = TargetActor->GetName();

	const UDA_InventoryComponent* Inventory = TargetActor->FindComponentByClass<UDA_InventoryComponent>();
	if (!IsValid(Inventory)) return;

	DataPack.bHasInventoryComponent = true;

	const TArray<UDA_InventoryItem*>& Items = Inventory->GetItems();
	DataPack.Items.Reserve(Items.Num());

	for (const UDA_InventoryItem* Item : Items)
	{
		if (!IsValid(Item)) continue;

		FRepData::FInventoryItemDebugEntry Entry;
		Entry.ItemName = Item->GetName();
		Entry.StartCoordinates = Item->GetStartCoordinates().ToString();
		Entry.bIsInGrid = Item->IsInGrid();

		if (const UDA_InventoryItemDefinition* Definition = Item->GetDefinition())
		{
			Entry.DefinitionName = Definition->Name.ToString();
			Entry.DefinitionSize = Definition->Size.ToString();
		}
		else
		{
			Entry.DefinitionName = TEXT("None");
			Entry.DefinitionSize = TEXT("N/A");
		}

		DataPack.Items.Add(MoveTemp(Entry));
	}
}

void FDA_GameplayDebuggerCategory_Inventory::DrawData(APlayerController* OwnerPC, FGameplayDebuggerCanvasContext& CanvasContext)
{
	FGameplayDebuggerCategory::DrawData(OwnerPC, CanvasContext);
	
	const float StartX = CanvasContext.CursorX;
	
	CanvasContext.Printf(TEXT("{white}Owner: {yellow}%s"), *DataPack.OwnerName);

	if (!DataPack.bHasInventoryComponent)
	{
		CanvasContext.Printf(TEXT("{red}No inventory component found on target actor!"));
		return;
	}

	CanvasContext.Printf(TEXT("{white}Items {yellow}[%d]{white}:"), DataPack.Items.Num());
	
	const float ColIdxX			= StartX + 8.f;
	const float ColNameX		= StartX + 55.f;
	const float ColCoordinatesX	= StartX + 250.f;
	const float ColDefinitionX	= StartX + 400.f;
	const float ColSizeX		= StartX + 700.f;
	const float ColGridX		= StartX + 800.f;

	for (int32 i = 0; i < DataPack.Items.Num(); ++i)
	{
		const FRepData::FInventoryItemDebugEntry& Entry = DataPack.Items[i];
		const float RowY = CanvasContext.CursorY;

		CanvasContext.CursorX = ColIdxX;			CanvasContext.CursorY = RowY;
		CanvasContext.Printf(TEXT("{white}[%d]"), i);

		CanvasContext.CursorX = ColNameX;			CanvasContext.CursorY = RowY;
		CanvasContext.Printf(TEXT("{cyan}%s"), *Entry.ItemName);

		CanvasContext.CursorX = ColCoordinatesX;	CanvasContext.CursorY = RowY;
		CanvasContext.Printf(TEXT("{grey}Coordinates: {white}%s"), *Entry.StartCoordinates);

		CanvasContext.CursorX = ColDefinitionX;		CanvasContext.CursorY = RowY;
		CanvasContext.Printf(TEXT("{grey}Name: {white}\"%s\""), *Entry.DefinitionName);

		CanvasContext.CursorX = ColSizeX;			CanvasContext.CursorY = RowY;
		CanvasContext.Printf(TEXT("{grey}Size: {white}%s"), *Entry.DefinitionSize);

		const TCHAR* GridColor = Entry.bIsInGrid ? TEXT("{green}") : TEXT("{red}");
		const TCHAR* GridText  = Entry.bIsInGrid ? TEXT("True") : TEXT("False");
		
		CanvasContext.CursorX = ColGridX;			CanvasContext.CursorY = RowY;
		CanvasContext.Printf(TEXT("{grey}InGrid: %s%s\n"), GridColor, GridText);
	}
}

TSharedRef<FGameplayDebuggerCategory> FDA_GameplayDebuggerCategory_Inventory::MakeInstance()
{
	return MakeShareable(new FDA_GameplayDebuggerCategory_Inventory());
}

void FDA_GameplayDebuggerCategory_Inventory::FRepData::FInventoryItemDebugEntry::Serialize(FArchive& Ar)
{
	Ar << ItemName;
	Ar << StartCoordinates;
	Ar << DefinitionName;
	Ar << DefinitionSize;
	Ar << bIsInGrid;
}

void FDA_GameplayDebuggerCategory_Inventory::FRepData::Serialize(FArchive& Ar)
{
	Ar << OwnerName;
	Ar << bHasInventoryComponent;

	int32 NumItems = Items.Num();
	Ar << NumItems;
	if (Ar.IsLoading())
	{
		Items.SetNum(NumItems);
	}

	for (int32 Index = 0; Index < NumItems; ++Index)
	{
		Items[Index].Serialize(Ar);
	}
}

#endif

