
#include "Characters/Enemy/Minion_Fey.h"
#include "Components/CombatComponent_LongRange.h"


AMinion_Fey::AMinion_Fey()
{
	RangeComp = CreateDefaultSubobject<UCombatComponent_LongRange>(TEXT("Range Component"));
}

void AMinion_Fey::Attack()
{
	if (bRandomAttacks) RangeComp->EnemyRandomAttack();
	else RangeComp->EnemyComboAttack();
}
