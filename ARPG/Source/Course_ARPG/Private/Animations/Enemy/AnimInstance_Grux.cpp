
#include "Animations/Enemy/AnimInstance_Grux.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Characters/Enemy/EnemyCharacter.h"
#include "Characters/Enemy/EnemyController.h"
#include "Components/CombatComponent_LongRange.h"


void UAnimInstance_Grux::HandleLongRangeAttack()
{
	if (!PawnRef) return;
	if (UCombatComponent_LongRange* LongCombatComp = PawnRef->FindComponentByClass<UCombatComponent_LongRange>())
	{
		LongCombatComp->SpawnProjectile();
	}
}


void UAnimInstance_Grux::HandleChargeStart(const bool bIsReadyToCharge) const
{
	if (!PawnRef) return;
	if (AEnemyCharacter* EnemyRef = Cast<AEnemyCharacter>(PawnRef))
	{
		EnemyRef->GetEnemyController()->GetBlackboardComp()->SetValueAsBool(BlackboardChargeKey, bIsReadyToCharge);
	}
}


void UAnimInstance_Grux::SetIsCharging(const bool IsCharging)
{
	bIsCharging = IsCharging;
}