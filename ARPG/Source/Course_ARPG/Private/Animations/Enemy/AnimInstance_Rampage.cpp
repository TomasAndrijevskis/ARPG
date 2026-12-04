
#include "Animations/Enemy/AnimInstance_Rampage.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Characters/Enemy/EnemyCharacter.h"
#include "Characters/Enemy/EnemyController.h"
#include "Combat/Abilities/EnemyAbilities/AbComp_GroundSmash.h"


void UAnimInstance_Rampage::HandleSmashingGround() const
{
	if (!PawnRef) return;
	if (UAbComp_GroundSmash* GroundSmash = PawnRef->FindComponentByClass<UAbComp_GroundSmash>())
	{
		GroundSmash->StartAbility();
	}
}


void UAnimInstance_Rampage::SetIsSmashingGround(const bool bIsSmashing)
{
	if (!PawnRef) return;
	if (AEnemyCharacter* EnemyRef = Cast<AEnemyCharacter>(PawnRef))
	{
		if (!bIsSmashing) EnemyRef->GetEnemyController()->GetBlackboardComp()->SetValueAsEnum(TEXT("CurrentState"), static_cast<uint8>(EEnemyStates::Melee));
		bIsSmashingGround = bIsSmashing;
	}
}
