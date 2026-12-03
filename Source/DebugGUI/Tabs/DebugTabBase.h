// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "DebugTabBase.generated.h"

#define BEGIN_SECTION(InName) \
	{ \
		const char* Name = InName; \
		BeginSection(Name);

#define END_SECTION() \
		EndSection(Name); \
	}

/**
 * 
 */
UCLASS()
class DEBUGGUI_API UDebugTabBase : public UObject
{
	GENERATED_BODY()

public:
	UDebugTabBase();
	
	/** The same as BeginPlay(). */
	virtual void OnInitialize();

	/** Use to draw ImGui elements inside the tab. Not all runtime logic could work here if that is happening - move it to OnTick(). */
	virtual void OnDraw();

	/**
	 * Handles game logic (such as drawing debug primitives or
	 * preparing info for OnDraw()/OnDrawOverlay()) free of any ImGui calls.
	 */
	virtual void OnTick();

	FORCEINLINE FName GetTabName() const { return TabName; };
	
protected:
	UPROPERTY()
	TWeakObjectPtr<class ADA_Character> Player;
	
	UPROPERTY()
	TWeakObjectPtr<class ADA_PlayerController> Controller;
	
	/** The name to show in ImGui window's tab. */
	FName TabName;

	void DrawDebugMessage(const TCHAR* Text, FColor Color = FColor::Cyan, float DisplayTime = 1.0f);
	void ExecuteCommand(const TCHAR* Cmd) const;

	void SwitchToGameInput() const;
	void SwitchToDebugGUI() const;
	
	/** Draws a section to group debug info and utilities. */
	static void BeginSection(const char* Name);
	static void EndSection(const char* Name);

private:
	APawn* GetPlayerPawn() const;
};
