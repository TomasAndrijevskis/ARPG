
#pragma once

#include "CoreMinimal.h"
#include "BaseClass/UpgradeWidget_Base.h"
#include "Data/EAttributes.h"
#include "AttributeUpgradeWidget.generated.h"


class UVerticalBox;
class UInfoHeader;
class UInfoFooter;
class UAttributeUpgradeSlot;

UCLASS()
class COURSE_ARPG_API UAttributeUpgradeWidget : public UUpgradeWidget_Base
{
	GENERATED_BODY()

public:

	void ResetDisplayData();
	
private:

	virtual void CreateUpgradeWidgetBase() override;
	
	void CreateAttributesUpgradeScreen(const EAttributes& Attribute);

	virtual void HandleVisibilityChanged(ESlateVisibility Vis) override;

	virtual void OnHeaderCreated() override;
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<UAttributeUpgradeSlot> AttributeUpgradeSlotClass;
};
