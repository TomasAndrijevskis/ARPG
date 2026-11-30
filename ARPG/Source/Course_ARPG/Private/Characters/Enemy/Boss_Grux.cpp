
#include "Characters/Enemy/Boss_Grux.h"
#include "Components/CombatComponent_CloseRange.h"
#include "Components/CombatComponent_LongRange.h"
#include "Components/TraceComponent.h"


ABoss_Grux::ABoss_Grux()
{
	TraceComp = CreateDefaultSubobject<UTraceComponent>(TEXT("Trace Component"));
	RangeComp = CreateDefaultSubobject<UCombatComponent_LongRange>(TEXT("Range Component"));
	MeleeComp = CreateDefaultSubobject<UCombatComponent_CloseRange>(TEXT("Melee Component"));
}


void ABoss_Grux::Attack()
{
	if (bRandomAttacks) MeleeComp->EnemyRandomAttack();
	else MeleeComp->EnemyComboAttack();
}
