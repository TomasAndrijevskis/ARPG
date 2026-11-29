
#include "Components/CombatComponent_CloseRange.h"
#include "Characters/ARPG_Character_Base.h"


void UCombatComponent_CloseRange::PlayerComboAttack()
{
	if (!HasEnoughResource() || !bCanAttack) return;
	Super::PlayerComboAttack();
	CharacterRef->PlayAnimMontage(AttackAnimations[ComboCounter]);
	OnAttackPerformedDelegate.Broadcast(AttackCost);
}