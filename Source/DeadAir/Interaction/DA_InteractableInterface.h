// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "DA_InteractableInterface.generated.h"

// This class does not need to be modified.
UINTERFACE()
class UDA_InteractableInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class DEADAIR_API IDA_InteractableInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:

	virtual void OnInteracted(class ADA_Character* Character) = 0;
};
