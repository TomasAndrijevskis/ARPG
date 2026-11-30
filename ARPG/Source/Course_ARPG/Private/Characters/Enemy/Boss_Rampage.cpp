
#include "Characters/Enemy/Boss_Rampage.h"
#include "Combat/Abilities/EnemyAbilities/AbComp_GroundSmash.h"
#include "Components/CombatComponent_CloseRange.h"
#include "Components/StatsComponent.h"
#include "Components/TraceComponent.h"


ABoss_Rampage::ABoss_Rampage()
{
	GroundSmashComp = CreateDefaultSubobject<UAbComp_GroundSmash>(TEXT("Ground Smash Component"));
	TraceComp = CreateDefaultSubobject<UTraceComponent>(TEXT("Trace Component"));
	MeleeComp = CreateDefaultSubobject<UCombatComponent_CloseRange>(TEXT("Melee Component"));
}


void ABoss_Rampage::ActivateSecondPhase()
{
	Super::ActivateSecondPhase();
	StatsComp->SetStatValue(EStats::MagDmgResistance, StatsComp->GetStatValue(EStats::MagDmgResistance) * 2);
	StatsComp->SetStatValue(EStats::PhysDmgResistance, StatsComp->GetStatValue(EStats::PhysDmgResistance) * 2);
}


void ABoss_Rampage::Attack()
{
	UE_LOG(LogTemp, Error, TEXT("ABoss_Rampage::Attack"));
	if (bRandomAttacks) MeleeComp->EnemyRandomAttack();
	else MeleeComp->EnemyComboAttack();
}