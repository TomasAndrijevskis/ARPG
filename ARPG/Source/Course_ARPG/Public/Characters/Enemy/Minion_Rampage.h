
#pragma once

#include "CoreMinimal.h"
#include "Minion.h"
#include "Minion_Rampage.generated.h"


class UAbComp_GroundSmash;

UCLASS()
class COURSE_ARPG_API AMinion_Rampage : public AMinion
{
	GENERATED_BODY()

public:
	
	AMinion_Rampage();

	virtual void Attack() override;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UAbComp_GroundSmash* GroundSmashComp;
};
