
#pragma once

#include "CoreMinimal.h"
#include "UI/BaseClass/UserWidget_Base.h"
#include "UpgradeWidget_Base.generated.h"


class UAbilityUpgradeSlotWidget;
class UInfoFooter;
class UInfoHeader;
class UVerticalBox;

UCLASS(abstract)
class COURSE_ARPG_API UUpgradeWidget_Base : public UUserWidget_Base
{
	GENERATED_BODY()

	
protected:

	UPROPERTY(meta = (BindWidget))
	UVerticalBox* VerticalBox_Slots;
	
	virtual void NativeConstruct() override;

	virtual void OnHeaderCreated(){};
	
	UPROPERTY()
	UInfoHeader* InfoHeaderWidgetRef;
	
private:
	
	void Init();
	
	void CreateUpgradeInfoHeader();

	void CreateUpgradeInfoFooter();

	virtual void CreateUpgradeWidgetBase(){};

	UPROPERTY(EditAnywhere)
	TSubclassOf<UInfoHeader> InfoHeaderWidgetClass;

	UPROPERTY(EditAnywhere)
	TSubclassOf<UInfoFooter> InfoFooterWidgetClass;
};
