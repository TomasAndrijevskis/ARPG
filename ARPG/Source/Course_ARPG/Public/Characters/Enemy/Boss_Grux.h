
#pragma once

#include "CoreMinimal.h"
#include "Boss.h"
#include "Components/CombatComponent_CloseRange.h"
#include "Boss_Grux.generated.h"


UCLASS()
class COURSE_ARPG_API ABoss_Grux : public ABoss
{
	GENERATED_BODY()

public:
	
	ABoss_Grux();

	virtual float GetAnimDuration() const override {return MeleeComp->AnimDuration;};

	virtual void Attack() override;
};
