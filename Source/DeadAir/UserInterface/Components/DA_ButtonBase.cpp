// CopyRight © Dead Air Game. All Rights Reserved.


#include "DA_ButtonBase.h"

#include "CommonTextBlock.h"

void UDA_ButtonBase::NativePreConstruct()
{
	Super::NativePreConstruct();

	if (TextBlock)
	{
		TextBlock->SetText(Text);
	}
}
