
#include "UI/AttributeUpgradeWidget.h"
#include "Characters/Player/MainCharacter_Base.h"
#include "Components/LevelingComponent.h"
#include "Components/VerticalBox.h"
#include "Kismet/GameplayStatics.h"
#include "UI/InfoHeader.h"
#include "UI/AttributeUpgradeSlot.h"


void UAttributeUpgradeWidget::CreateUpgradeWidgetBase()
{
	AMainCharacter_Base* PlayerRef = Cast<AMainCharacter_Base>(UGameplayStatics::GetPlayerPawn(GetWorld(),0));
	if (!PlayerRef) return;
	for (const auto& Attribute : PlayerRef->GetAttributesArray())
	{
		CreateAttributesUpgradeScreen(Attribute);
	}
}


void UAttributeUpgradeWidget::CreateAttributesUpgradeScreen(const EAttributes& Attribute)
{
	if (!AttributeUpgradeSlotClass) return;
	UAttributeUpgradeSlot* StatUpgradeSlot = Cast<UAttributeUpgradeSlot>(CreateWidget(this, AttributeUpgradeSlotClass));
	if (!StatUpgradeSlot) return;
	VerticalBox_Slots->AddChild(StatUpgradeSlot);
	StatUpgradeSlot->Init(Attribute);
}


void UAttributeUpgradeWidget::HandleVisibilityChanged(ESlateVisibility Vis)
{
	Super::HandleVisibilityChanged(Vis);
	if (Vis == ESlateVisibility::Visible)
	{
		if (!InfoHeaderWidgetRef) return;
		if (const APawn* OwnerRef = GetOwningPlayer()->GetPawn())
		{
			if (ULevelingComponent* LevelComp = OwnerRef->FindComponentByClass<ULevelingComponent>())
			{
				InfoHeaderWidgetRef->SetPointsAmount(LevelComp->GetCurrentAttributePointsAmount());
			}
		}
	}
}


void UAttributeUpgradeWidget::ResetDisplayData()
{
	for (const auto& ChildrenSlot : VerticalBox_Slots->GetAllChildren())
	{
		if (UAttributeUpgradeSlot* AttributeSlot = Cast<UAttributeUpgradeSlot>(ChildrenSlot))
		{
			AttributeSlot->ResetDisplayData();
		}
	}
}


void UAttributeUpgradeWidget::OnHeaderCreated()
{
	if (InfoHeaderWidgetRef) InfoHeaderWidgetRef->Init(EUpgradePointType::Attributes);
}
