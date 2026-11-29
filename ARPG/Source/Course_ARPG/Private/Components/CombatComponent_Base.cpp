
#include "Components/CombatComponent_Base.h"
#include "Characters/ARPG_Character_Base.h"
#include "Kismet/KismetMathLibrary.h"
#include "Interfaces/MainPlayer.h"


void UCombatComponent_Base::BeginPlay()
{
	Super::BeginPlay();
	CharacterRef = GetOwner<AARPG_Character_Base>();
}


void UCombatComponent_Base::PlayerComboAttack()
{
	bCanAttack = false;
	ComboCounter++;
	int MaxCombo = AttackAnimations.Num();
	ComboCounter = UKismetMathLibrary::Wrap(ComboCounter, -1, MaxCombo-1);
}


void UCombatComponent_Base::EnemyComboAttack()
{
	UE_LOG(LogTemp, Error, TEXT("EnemyComboAttack"));
	if (ComboCounter == AttackAnimations.Num() - 1) ComboCounter = 0;
	else ComboCounter++;
	AnimDuration = CharacterRef->PlayAnimMontage(AttackAnimations[ComboCounter]);
}

void UCombatComponent_Base::EnemyRandomAttack()
{
	int RandomIndex = FMath::RandRange(0, AttackAnimations.Num() - 1);
	AnimDuration = CharacterRef->PlayAnimMontage(AttackAnimations[RandomIndex]);
}


bool UCombatComponent_Base::HasEnoughResource()
{
	if (!CharacterRef->Implements<UMainPlayer>()) return false;
	IMainPlayer* IPlayerRef = Cast<IMainPlayer>(CharacterRef);
	if (!IPlayerRef) return false;
	if (IsResourceMana) return IPlayerRef->HasEnoughMana(AttackCost);
	return IPlayerRef->HasEnoughStamina(AttackCost);
}


void UCombatComponent_Base::HandleResetAttack()
{
	bCanAttack = true;
}


void UCombatComponent_Base::SetCanAttack(bool CanAttack){bCanAttack = CanAttack;}