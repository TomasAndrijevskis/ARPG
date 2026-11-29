
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CombatComponent_Base.generated.h"


class AARPG_Character_Base;

DECLARE_MULTICAST_DELEGATE_OneParam(FOnAttackPerformed, float);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class COURSE_ARPG_API UCombatComponent_Base : public UActorComponent
{
	GENERATED_BODY()
	
public:	
	
	UFUNCTION(BlueprintCallable)//character's class
	virtual void PlayerComboAttack();

	UFUNCTION()
	virtual void EnemyComboAttack();

	UFUNCTION()
	virtual void EnemyRandomAttack();
	
	UFUNCTION(BlueprintCallable)//anim instance class
	void HandleResetAttack();

	void SetCanAttack(bool CanAttack);
	
	virtual void SpawnProjectile(){};

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	bool bCanAttack = true;

	UPROPERTY()
	float AnimDuration;

	FOnAttackPerformed OnAttackPerformedDelegate;
	
protected:
	
	virtual void BeginPlay() override;

	bool HasEnoughResource();
	
	UPROPERTY(EditAnywhere)
	TArray<UAnimMontage*> AttackAnimations;

	UPROPERTY()
	AARPG_Character_Base* CharacterRef;

	UPROPERTY(VisibleAnywhere)
	int32 ComboCounter = 0;
	
	UPROPERTY(EditAnywhere)
	float AttackCost = 5.0f;

	UPROPERTY(EditAnywhere)
	bool IsResourceMana;
};