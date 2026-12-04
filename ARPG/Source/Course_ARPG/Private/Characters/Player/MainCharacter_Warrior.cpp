
#include "Characters/Player/MainCharacter_Warrior.h"
#include "Animations/Player/AnimInstance_Player.h"
#include "Animations/Player/AnimInstance_Warrior.h"
#include "Combat/Abilities/PlayerAbilities/AbComp_DamageIncrease.h"
#include "Combat/Abilities/PlayerAbilities/AbComp_Invincibility.h"
#include "Combat/Abilities/PlayerAbilities/AbComp_LifeStealAttack.h"
#include "Combat/Abilities/PlayerAbilities/AbComp_RangeAttack.h"
#include "Components/BlockComponent.h"
#include "Components/CombatComponent_CloseRange.h"
#include "Components/StatsComponent.h"
#include "Components/TraceComponent.h"


AMainCharacter_Warrior::AMainCharacter_Warrior()
{
	TraceComp = CreateDefaultSubobject<UTraceComponent>(TEXT("Trace Component"));
	CombatComp = CreateDefaultSubobject<UCombatComponent_CloseRange>(TEXT("Combat Component"));
	BlockComp = CreateDefaultSubobject<UBlockComponent>(TEXT("Block Component"));
	
	AbilityComp_DamageIncrease = CreateDefaultSubobject<UAbComp_DamageIncrease>(TEXT("Damage Increase"));
	AbilityComp_RangeAttack = CreateDefaultSubobject<UAbComp_RangeAttack>(TEXT("Range Attack"));
	AbilityComp_LifeStealAttack = CreateDefaultSubobject<UAbComp_LifeStealAttack>(TEXT("Life Steal Attack"));
	AbilityComp_Invincibility = CreateDefaultSubobject<UAbComp_Invincibility>(TEXT("Invincibility"));
	
	AddToAbilitiesArray(AbilityComp_DamageIncrease);
	AddToAbilitiesArray(AbilityComp_RangeAttack);
	AddToAbilitiesArray(AbilityComp_LifeStealAttack);
	AddToAbilitiesArray(AbilityComp_Invincibility);
}


void AMainCharacter_Warrior::BeginPlay()
{
	Super::BeginPlay();
	CombatComp->OnAttackPerformedDelegate.AddUObject(this, &AMainCharacter_Base::ReduceStamina);
	BlockComp->OnBlockDelegate.AddUObject(this, &AMainCharacter_Base::ReduceStamina);
	TraceComp->OnHitDelegate.AddUObject(AbilityComp_LifeStealAttack, &UAbComp_LifeStealAttack::HandleLifeStealOnHit);
}


void AMainCharacter_Warrior::BindAbilityDelegates()
{
	/*AbilityComp_DamageIncrease->OnAbilityUnlockedDelegate.AddUObject(this, &AMainCharacter_Base::CreateAbilitiesFooterPanel);
	AbilityComp_RangeAttack->OnAbilityUnlockedDelegate.AddUObject(this, &AMainCharacter_Base::CreateAbilitiesFooterPanel);
	AbilityComp_LifeStealAttack->OnAbilityUnlockedDelegate.AddUObject(this, &AMainCharacter_Base::CreateAbilitiesFooterPanel);
	AbilityComp_Invincibility->OnAbilityUnlockedDelegate.AddUObject(this, &AMainCharacter_Base::CreateAbilitiesFooterPanel);
*/
	Cast<UAnimInstance_Warrior>(PlayerAnimInstance)->OnDamageIncreaseRequested.AddUObject(AbilityComp_DamageIncrease, &UAbComp_DamageIncrease::SpawnParticle);
	Cast<UAnimInstance_Warrior>(PlayerAnimInstance)->OnStealLifeRequested.AddUObject(AbilityComp_LifeStealAttack, &UAbComp_LifeStealAttack::SpawnParticle);
	Cast<UAnimInstance_Warrior>(PlayerAnimInstance)->OnLightningBallSummoned.AddUObject(AbilityComp_RangeAttack, &UAbComp_RangeAttack::SpawnProjectile);
	Cast<UAnimInstance_Warrior>(PlayerAnimInstance)->OnInvincibilityRequested.AddUObject(AbilityComp_Invincibility, &UAbComp_Invincibility::ApplyInvincibility);
}


bool AMainCharacter_Warrior::CanTakeDamage(AActor* Opponent, float Damage, const UDamageType* DamageType) const
{
	if (PlayerAnimInstance->bIsBlocking) return !BlockComp->CanBlock(Opponent);
	return Super::CanTakeDamage(Opponent, Damage, DamageType);
}


void AMainCharacter_Warrior::Attack()
{
	PlayerAnimInstance->bIsBlocking = false;
	Super::Attack();
}

void AMainCharacter_Warrior::Block(bool IsBlocking)
{
	PlayerAnimInstance->bIsBlocking = IsBlocking;
}


float AMainCharacter_Warrior::GetDamageMultiplier()
{
	if (AbilityComp_DamageIncrease->IsAbilityActive()) return AbilityComp_DamageIncrease->GetEnhancedDamageMultiplier();
	return 1.f;
}


void AMainCharacter_Warrior::SetArmor(const float Armor){StatsComp->SetStatValue(EStats::Armor, Armor);StatsComp->SetStatValue(EStats::MaxArmor, Armor);}


float AMainCharacter_Warrior::GetPhysicalDamage(){return StatsComp->GetStatValue(EStats::PhysicalStrength) * GetDamageMultiplier();}
