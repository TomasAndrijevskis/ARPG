
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Data/EUpgradePointType.h"
#include "InfoHeader.generated.h"


class AMainCharacter_Base;
class UTextBlock;

UCLASS()
class COURSE_ARPG_API UInfoHeader : public UUserWidget
{
	GENERATED_BODY()

public:
	
	void SetPointsAmount(const int NewAmount);

	void Init(EUpgradePointType Type);

private:

	UPROPERTY(meta = (BindWidget))
	UTextBlock* Text_PointsText;

	UPROPERTY(meta = (BindWidget))
	UTextBlock* Text_PointsValue;
};
