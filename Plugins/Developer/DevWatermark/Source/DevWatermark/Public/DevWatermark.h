// CopyRight © Dead Air Game. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

DECLARE_LOG_CATEGORY_EXTERN(LogDevWatermark, Log, All)

class FDevWatermarkModule : public IModuleInterface
{
public:
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;

	void SetBuildName(const FString& InBuildName) { BuildName = InBuildName; }
	FORCEINLINE const FString& GetBuildName() const { return BuildName; }

private:
	void CreateDevWatermark();

	TSharedPtr<SWidget> DevNoticeWidget;
	FDelegateHandle OnViewportCreated;

	FString BuildName = TEXT("test_development_build");
};
