// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DebugGUI.generated.h"

UCLASS()
class DEBUGGUI_API ADebugGUI : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ADebugGUI();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	UPROPERTY()
	TWeakObjectPtr<APlayerController> PlayerController;
	
	UPROPERTY()
	TArray<TObjectPtr<class UDebugTabBase>> Tabs;

	bool bLastInputMode = false;
	
	/** Creates a new debug tab of the specified type and adds it to the tab list. */
	template<typename Type> void AddDebugTab()
	{
		Tabs.Add(NewObject<Type>(this, Type::StaticClass()));
	}
	
	void DrawGUI(const bool& bInputMode);
	void UpdateInputMode(bool bInInputMode);
	void SetupImGuiStyle();
};
