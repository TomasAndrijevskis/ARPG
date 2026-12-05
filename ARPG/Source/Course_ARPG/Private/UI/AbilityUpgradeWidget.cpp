
#include "UI/AbilityUpgradeWidget.h"
#include "Characters/Player/MainCharacter_Base.h"
#include "Components/LevelingComponent.h"
#include "Components/VerticalBox.h"
#include "Kismet/GameplayStatics.h"
#include "UI/AbilityUpgradeSlotWidget.h"
#include "UI/InfoHeader.h"


void UAbilityUpgradeWidget::CreateUpgradeWidgetBase()
{
	AMainCharacter_Base* PlayerRef = Cast<AMainCharacter_Base>(UGameplayStatics::GetPlayerPawn(GetWorld(),0));
	if (!PlayerRef) return;
	for (const auto& Ability : PlayerRef->GetAbilitiesArray())
	{
		CreateAbilityUpgradeScreen(Ability);
	}
}


void UAbilityUpgradeWidget::CreateAbilityUpgradeScreen(UAbilityComponent_Player* AbilityCompRef)
{
	if (!AbilityUpgradeSlotClass) return;
	if (UAbilityUpgradeSlotWidget* AbilityUpgradeSlotRef = Cast<UAbilityUpgradeSlotWidget>(CreateWidget(this, AbilityUpgradeSlotClass)))
	{
		VerticalBox_Slots->AddChild(AbilityUpgradeSlotRef);
		AbilityUpgradeSlotRef->Init(AbilityCompRef);
	}
}


void UAbilityUpgradeWidget::HandleVisibilityChanged(ESlateVisibility Vis)
{
	Super::HandleVisibilityChanged(Vis);
	if (Vis == ESlateVisibility::Visible)
	{
		if (!InfoHeaderWidgetRef) return;
		if (const APawn* OwnerRef = GetOwningPlayer()->GetPawn())
		{
			if (ULevelingComponent* LevelComp = OwnerRef->FindComponentByClass<ULevelingComponent>())
			{
				InfoHeaderWidgetRef->SetPointsAmount(LevelComp->GetCurrentAbilityPointsAmount());
			}
		}
	}
}


void UAbilityUpgradeWidget::ResetDisplayData()
{
	for (const auto& ChildrenSlot : VerticalBox_Slots->GetAllChildren())
	{
		if (UAbilityUpgradeSlotWidget* AttributeSlot = Cast<UAbilityUpgradeSlotWidget>(ChildrenSlot))
		{
			AttributeSlot->ResetDisplayData();
		}
	}
}


void UAbilityUpgradeWidget::OnHeaderCreated()
{
	if (InfoHeaderWidgetRef) InfoHeaderWidgetRef->Init(EUpgradePointType::Abilities);
}
