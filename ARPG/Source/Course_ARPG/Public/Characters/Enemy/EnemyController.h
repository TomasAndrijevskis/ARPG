
#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Data/EEnemyStates.h"
#include "EnemyController.generated.h"


class AEnemyCharacter;

UCLASS()
class COURSE_ARPG_API AEnemyController : public AAIController
{
	GENERATED_BODY()

public:
	
	virtual void OnPossess(APawn* aPawn) override;

	void HandleDeath();

	UFUNCTION(BlueprintCallable)
	virtual void DetectPawn(APawn* DetectedPawn, APawn* PawnToDetect, EEnemyStates NewEnemyState);

	void TrySetupAI();

	void OnConfigLoaded() {bIsConfigLoaded = true;}
	
	UBlackboardComponent* GetBlackboardComp() const {return BC ? BC : nullptr;}

protected:

	virtual void BeginPlay() override;
	
private:

	UFUNCTION()
	void HandlePlayerDeath();

	void SetupAI();
	
	UPROPERTY()
	AEnemyCharacter* OwnerRef;

	UPROPERTY()
	UBlackboardComponent* BC;

	bool bIsConfigLoaded = false;
};
