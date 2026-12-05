
#pragma once

#include "CoreMinimal.h"
#include "CombatComponent_Base.h"
#include "CombatComponent_LongRange.generated.h"


class AMainCharacter_Base;

UCLASS()
class COURSE_ARPG_API UCombatComponent_LongRange : public UCombatComponent_Base
{
	GENERATED_BODY()

public:

	virtual void PlayerComboAttack() override;

	void ChangeProjectileClass(const TSubclassOf<AActor>& NewProjectileClass);

	void RevertBaseProjectileClass();
	
	virtual void SpawnProjectile() override;

protected:

	virtual void BeginPlay() override;
	
private:

	void GetLocations(FVector& SpawnLocation, FVector& TargetLocation) const;

	float GetDamage();

	float GetElementalDamageModificator() const;
	
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<AActor> BaseProjectileClass;

	UPROPERTY()
	TSubclassOf<AActor> CurrentProjectileClass;
	
	UPROPERTY(EditAnywhere)
	FName ComponentName = FName("ProjectileSpawnLocation");

	UPROPERTY(EditAnywhere)
	float AliveTime = 3.0f;
	
	FTimerHandle ProjectileTimerHandle;
};
