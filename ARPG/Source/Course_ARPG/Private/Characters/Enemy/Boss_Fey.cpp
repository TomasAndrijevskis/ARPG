
#include "Characters/Enemy/Boss_Fey.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Characters/Enemy/EnemyController.h"
#include "Data/EStats.h"
#include "Combat/Abilities/EnemyAbilities/AbComp_PoisonExplosion.h"
#include "Combat/Abilities/EnemyAbilities/AbComp_SummonMinions.h"
#include "Components/CombatComponent_LongRange.h"
#include "Components/StatsComponent.h"


ABoss_Fey::ABoss_Fey()
{
	PoisonExplosionComp = CreateDefaultSubobject<UAbComp_PoisonExplosion>(TEXT("Poison Explosion"));
	SummonMinionsComp = CreateDefaultSubobject<UAbComp_SummonMinions>(TEXT("Summon Minions"));
	RangeComp = CreateDefaultSubobject<UCombatComponent_LongRange>(TEXT("Range Component"));
}

void ABoss_Fey::ReceiveDamage(AActor* DamagedActor, const float Damage, const class UDamageType* DamageType,class AController* InstigatedBy, AActor* DamageCauser)
{
	Super::ReceiveDamage(DamagedActor, Damage, DamageType, InstigatedBy, DamageCauser);
	HandleBehaviour();
}


void ABoss_Fey::HandleBehaviour()
{
	float CurrentHealthPercent = StatsComp->GetStatPercentage(EStats::Health, EStats::MaxHealth);
	if (MeleeAttacksCounter < MeleeAttackHealthThresholds.Num() && CurrentHealthPercent <= MeleeAttackHealthThresholds[MeleeAttacksCounter])
		SwitchToMeleeAttack();
	if (SummonCounter < SummonHealthThresholds.Num() && CurrentHealthPercent <= SummonHealthThresholds[SummonCounter])
		HandleSummonMinions();
}


void ABoss_Fey::SwitchToMeleeAttack()
{
	MeleeAttacksCounter++;
	GetEnemyController()->GetBlackboardComp()->SetValueAsEnum(TEXT("CurrentState"), static_cast<uint8>(EEnemyStates::Melee));
}


void ABoss_Fey::HandleSummonMinions()
{
	GetEnemyController()->GetBlackboardComp()->SetValueAsInt(TEXT("SummonTimes"), SummonCounter);
	SummonCounter++;
	GetEnemyController()->GetBlackboardComp()->SetValueAsEnum(TEXT("CurrentState"), static_cast<uint8>(EEnemyStates::Summon));
}


void ABoss_Fey::Attack()
{
	if (bRandomAttacks) RangeComp->EnemyRandomAttack();
	else RangeComp->EnemyComboAttack();
}
