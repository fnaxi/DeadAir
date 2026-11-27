// CopyRight © Dead Air Game. All Rights Reserved.


#include "DebugGUIWorldSubsystem.h"

#include "DebugGUI.h"

void UDebugGUIWorldSubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);

	GetWorld()->SpawnActor<ADebugGUI>();
}

