
#include "Characters/Enemy/Minion_Rampage.h"
#include "Combat/Abilities/EnemyAbilities/AbComp_GroundSmash.h"
#include "Components/CombatComponent_CloseRange.h"
#include "Components/TraceComponent.h"


AMinion_Rampage::AMinion_Rampage()
{
	TraceComp = CreateDefaultSubobject<UTraceComponent>(TEXT("Trace Component"));
	GroundSmashComp = CreateDefaultSubobject<UAbComp_GroundSmash>(TEXT("Ground Smash Component"));
	MeleeComp = CreateDefaultSubobject<UCombatComponent_CloseRange>(TEXT("Melee Component"));
}


void AMinion_Rampage::Attack()
{
	if (bRandomAttacks) MeleeComp->EnemyRandomAttack();
	else MeleeComp->EnemyComboAttack();
}
