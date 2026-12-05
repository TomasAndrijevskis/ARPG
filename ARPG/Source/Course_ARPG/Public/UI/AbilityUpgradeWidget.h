
#pragma once

#include "CoreMinimal.h"
#include "BaseClass/UpgradeWidget_Base.h"
#include "AbilityUpgradeWidget.generated.h"


class UAbilityComponent_Player;

UCLASS()
class COURSE_ARPG_API UAbilityUpgradeWidget : public UUpgradeWidget_Base
{
	GENERATED_BODY()

public:

	void ResetDisplayData();
	
private:

	virtual void CreateUpgradeWidgetBase() override;
	
	void CreateAbilityUpgradeScreen(UAbilityComponent_Player* AbilityCompRef);

	virtual void HandleVisibilityChanged(ESlateVisibility Vis) override;

	virtual void OnHeaderCreated() override;
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<UAbilityUpgradeSlotWidget> AbilityUpgradeSlotClass;
};
