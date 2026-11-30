// CopyRight © Dead Air Game. All Rights Reserved.


#include "DA_UIManagerSubsystem.h"

#include "Components/Image.h"

void UDA_UIManagerSubsystem::UpdateImageAtlasCoordinates(UImage* Image, const FIntPoint& Coordinates, const FIntPoint& Size)
{
	check(Image);
	
	UMaterialInterface* BaseMaterial = CastChecked<UMaterialInterface>(Image->GetBrush().GetResourceObject());
	
	UMaterialInstanceDynamic* DynamicMaterial = Cast<UMaterialInstanceDynamic>(BaseMaterial);
	if (!DynamicMaterial)
	{
		DynamicMaterial = UMaterialInstanceDynamic::Create(BaseMaterial, Image);
		check(DynamicMaterial);
		
		Image->SetBrushFromMaterial(DynamicMaterial);
	}
	
	DynamicMaterial->SetScalarParameterValue(FName(TEXT("Start X")),	Coordinates.X);
	DynamicMaterial->SetScalarParameterValue(FName(TEXT("Start Y")),	Coordinates.Y);
	DynamicMaterial->SetScalarParameterValue(FName(TEXT("Width")),		Size.X);
	DynamicMaterial->SetScalarParameterValue(FName(TEXT("Height")),		Size.Y);
}

