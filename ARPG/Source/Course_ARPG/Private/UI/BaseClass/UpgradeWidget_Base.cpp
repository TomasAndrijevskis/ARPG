
#include "UI/BaseClass/UpgradeWidget_Base.h"
#include "Components/VerticalBox.h"
#include "UI/InfoFooter.h"
#include "UI/InfoHeader.h"


void UUpgradeWidget_Base::NativeConstruct()
{
	Super::NativeConstruct();
	Init();
}


void UUpgradeWidget_Base::Init()
{
	CreateUpgradeInfoHeader();
	CreateUpgradeWidgetBase();
	CreateUpgradeInfoFooter();
}


void UUpgradeWidget_Base::CreateUpgradeInfoHeader()
{
	if (!InfoHeaderWidgetClass) return;
	InfoHeaderWidgetRef = Cast<UInfoHeader>(CreateWidget(this, InfoHeaderWidgetClass));
	if (!InfoHeaderWidgetRef) return;
	VerticalBox_Slots->AddChild(InfoHeaderWidgetRef);
	OnHeaderCreated();
}


void UUpgradeWidget_Base::CreateUpgradeInfoFooter()
{
	if (!InfoFooterWidgetClass) return;
	if (UInfoFooter* InfoFooterWidgetRef = Cast<UInfoFooter>(CreateWidget(this, InfoFooterWidgetClass)))
	{
		VerticalBox_Slots->AddChild(InfoFooterWidgetRef);
	}
}
