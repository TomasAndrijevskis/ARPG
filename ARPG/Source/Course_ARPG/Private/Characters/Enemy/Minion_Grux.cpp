
#include "Characters/Enemy/Minion_Grux.h"
#include "Components/CombatComponent_CloseRange.h"
#include "Components/TraceComponent.h"


AMinion_Grux::AMinion_Grux()
{
	TraceComp = CreateDefaultSubobject<UTraceComponent>(TEXT("Trace Component"));
	MeleeComp = CreateDefaultSubobject<UCombatComponent_CloseRange>(TEXT("Melee Component"));
}


void AMinion_Grux::Attack()
{
	if (bRandomAttacks) MeleeComp->EnemyRandomAttack();
	else MeleeComp->EnemyComboAttack();
}
