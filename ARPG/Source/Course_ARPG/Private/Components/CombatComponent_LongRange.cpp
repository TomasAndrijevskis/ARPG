
#include "Components/CombatComponent_LongRange.h"
#include "Characters/Player/MainCharacter_Mage.h"
#include "Combat/Projectiles/Projectile_Base.h"
#include "GameFramework/Character.h"
#include "Kismet/KismetMathLibrary.h"



void UCombatComponent_LongRange::BeginPlay()
{
	Super::BeginPlay();
	if (BaseProjectileClass) CurrentProjectileClass = BaseProjectileClass;
}


void UCombatComponent_LongRange::PlayerComboAttack()
{
	if (!HasEnoughResource() || !bCanAttack) return;
	Super::PlayerComboAttack();
	CharacterRef->PlayAnimMontage(AttackAnimations[ComboCounter]);
}


void UCombatComponent_LongRange::SpawnProjectile()
{
	if (!GetOwner() || !CurrentProjectileClass) return;
	OnAttackPerformedDelegate.Broadcast(AttackCost);
	FVector SpawnLocation;
	FVector TargetLocation;
	GetLocations(SpawnLocation, TargetLocation);
	const FRotator SpawnRotation = UKismetMathLibrary::FindLookAtRotation(SpawnLocation, TargetLocation);
	if (AProjectile_Base* Projectile = GetWorld()->SpawnActor<AProjectile_Base>(CurrentProjectileClass, SpawnLocation, SpawnRotation))
	{
		Projectile->SetProjectileOwner(GetOwner());
		Projectile->SetParams(GetDamage(), AliveTime);
		Projectile->StartAliveTimer();
	}
}


void UCombatComponent_LongRange::GetLocations(FVector& SpawnLocation, FVector& TargetLocation) const
{
	if (CharacterRef)
	{
		if (USceneComponent* SpawnPointComp = Cast<USceneComponent>(GetOwner()->GetDefaultSubobjectByName(ComponentName)))
		{
			SpawnLocation = SpawnPointComp->GetComponentLocation();
			TargetLocation = CharacterRef->GetTargetLocation(1000.f);
		}
	}
}


float UCombatComponent_LongRange::GetDamage()
{
	if (IFighter* OwnerRef = Cast<IFighter>(CharacterRef))
	{
		TSubclassOf<UDamageTypeBase> DamageType = OwnerRef->GetDamageType();
		if (DamageType == UPhysicalDamageType::StaticClass()) return OwnerRef->GetPhysicalDamage();
		return OwnerRef->GetMagicalDamage();
	}
	return 0.f;
}


float UCombatComponent_LongRange::GetElementalDamageModificator() const
{
	if (IFighter* OwnerRef = Cast<IFighter>(CharacterRef))
	{
		return OwnerRef->GetElementalDamageModificator();
	}
	return 0.f;
}


void UCombatComponent_LongRange::ChangeProjectileClass(const TSubclassOf<AActor>& NewProjectileClass){CurrentProjectileClass = NewProjectileClass;}

void UCombatComponent_LongRange::RevertBaseProjectileClass(){CurrentProjectileClass = BaseProjectileClass;}