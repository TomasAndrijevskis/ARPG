
#include "UI/InfoHeader.h"
#include "Components/LevelingComponent.h"
#include "Components/TextBlock.h"


void UInfoHeader::NativeConstruct()
{
	Super::NativeConstruct();
	if (const APawn* OwnerRef = GetOwningPlayer()->GetPawn())
	{
		if (ULevelingComponent* LevelComp = OwnerRef->FindComponentByClass<ULevelingComponent>())
		{
			LevelComp->OnAttributePointsUpdateDelegate.AddUObject(this, &UInfoHeader::SetPointsAmount);
			LevelComp->OnAbilityPointsUpdateDelegate.AddUObject(this, &UInfoHeader::SetPointsAmount);
		}
	}
}


void UInfoHeader::SetPointsAmount(const int NewAmount)
{
	Text_PointsValue->SetText(FText::AsNumber(NewAmount));
}