
#include "UI/InfoHeader.h"
#include "Components/LevelingComponent.h"
#include "Components/TextBlock.h"


void UInfoHeader::SetPointsAmount(const int NewAmount)
{
	Text_PointsValue->SetText(FText::AsNumber(NewAmount));
}


void UInfoHeader::Init(EUpgradePointType Type)
{
	if (const APawn* OwnerRef = GetOwningPlayer()->GetPawn())
	{
		if (ULevelingComponent* LevelComp = OwnerRef->FindComponentByClass<ULevelingComponent>())
		{
			switch (Type)
			{
				case EUpgradePointType::Attributes:
					LevelComp->OnAttributePointsUpdateDelegate.AddUObject(this, &UInfoHeader::SetPointsAmount); break;
				case EUpgradePointType::Abilities:
					LevelComp->OnAbilityPointsUpdateDelegate.AddUObject(this, &UInfoHeader::SetPointsAmount); break;
			}
		}
	}
}
