// CopyRight © Dead Air Game. All Rights Reserved.


#include "DA_UIManagerSubsystem.h"

#include "DA_MiscUtils.h"
#include "Components/Image.h"

void UDA_UIManagerSubsystem::UpdateImageAtlasCoordinates(UImage* Image, const FIntPoint& Coordinates, const FIntPoint& Size)
{
	check(Image && FDA_MiscUtils::AreCoordinatesValid(Coordinates))
	
	UMaterialInterface* BaseMaterial = Cast<UMaterialInterface>(Image->GetBrush().GetResourceObject());
	if (!ensure(BaseMaterial)) return;
	
	UMaterialInstanceDynamic* DynamicMaterial = Cast<UMaterialInstanceDynamic>(BaseMaterial);
	if (!DynamicMaterial)
	{
		DynamicMaterial = UMaterialInstanceDynamic::Create(BaseMaterial, Image);
		check(DynamicMaterial);
		
		Image->SetBrushFromMaterial(DynamicMaterial);
	}
	
	DynamicMaterial->SetScalarParameterValue(FName("Begin X"),	Coordinates.X);
	DynamicMaterial->SetScalarParameterValue(FName("Begin Y"),	Coordinates.Y);
	DynamicMaterial->SetScalarParameterValue(FName("Width"),	Size.X);
	DynamicMaterial->SetScalarParameterValue(FName("Height"),	Size.Y);
	
	Image->SetBrushFromMaterial(DynamicMaterial);
}

