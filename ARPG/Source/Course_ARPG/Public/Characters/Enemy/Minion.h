
#pragma once

#include "CoreMinimal.h"
#include "EnemyCharacter.h"
#include "Minion.generated.h"


class UMinionHealthBar;
class UWidgetComponent;

UCLASS()
class COURSE_ARPG_API AMinion : public AEnemyCharacter
{
	GENERATED_BODY()

public:
	
	AMinion();

	virtual void Tick(float DeltaTime) override;

	virtual void CreateHealthWidget() override;

protected:
	
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	UWidgetComponent* HealthBarWidgetComponent;
	
};
