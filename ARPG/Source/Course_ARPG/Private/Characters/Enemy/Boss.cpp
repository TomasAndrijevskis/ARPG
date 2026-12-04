
#include "Characters/Enemy/Boss.h"
#include "Blueprint/UserWidget.h"
#include "Characters/Player/ARPG_PlayerState.h"
#include "Data/EStats.h"
#include "Components/StatsComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Course_ARPG/Public/Objects/BossLocationDoor.h"
#include "Data/Characters/EnemyCharacterConfiguration.h"
#include "SaveGame/ARPG_GameInstance.h"
#include "UI/BossHealthBar.h"


void ABoss::CreateHealthWidget()
{
	if (!HealthBarWidgetClass) return;
	HealthBarWidgetRef = Cast<UBossHealthBar>(CreateWidget(GetWorld(), HealthBarWidgetClass));
	if (HealthBarWidgetRef)
	{
		HealthBarWidgetRef->AddToViewport();
		HealthBarWidgetRef->SetHealth(StatsComp->GetStatPercentage(EStats::Health, EStats::MaxHealth));
		Cast<UBossHealthBar>(HealthBarWidgetRef)->SetBossName(GetBossName());
		StatsComp->OnHealthPercentUpdateDelegate.AddUObject(HealthBarWidgetRef, &UBossHealthBar::SetHealth);
		StatsComp->OnHealthPercentUpdateDelegate.AddUObject(this, &ABoss::CheckSecondPhase);
	}
}


void ABoss::HandleDeath()
{
	if (AActor* BossDoor = UGameplayStatics::GetActorOfClass(GetWorld(), ABossLocationDoor::StaticClass()))
	{
		Cast<ABossLocationDoor>(BossDoor)->OnBossDiedDelegate.Broadcast();
	}
	if (APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0))
	{
		if (AARPG_PlayerState* PS = PC->GetPlayerState<AARPG_PlayerState>())
		{
			PS->AddDefeatedBoss(FName(*GetClass()->GetName()));
		}
	}
	Super::HandleDeath();
	if (UARPG_GameInstance* GameInstance = Cast<UARPG_GameInstance>(GetGameInstance()))
	{
		GameInstance->SaveAll();
	}
	HealthBarWidgetRef->RemoveFromParent();
}


void ABoss::LoadConfigData()
{
	Super::LoadConfigData();
	if (!CharacterData) return;
	BossName = CharacterData->BossName;
}


void ABoss::ReceiveDamage(AActor* DamagedActor, const float Damage, const class UDamageType* DamageType,class AController* InstigatedBy, AActor* DamageCauser)
{
	if (!GetCanTakeDamage()) return;
	Super::ReceiveDamage(DamagedActor, Damage, DamageType, InstigatedBy, DamageCauser);
}


void ABoss::CheckSecondPhase(const float CurrentHealthPercent)
{
	if (CurrentHealthPercent <= SecondPhaseHealthPercent && !IsSecondPhaseActive())
	{
		SetCanTakeDamage(false);
		//GetBlackboardComp()->SetValueAsEnum(TEXT("CurrentState"), static_cast<uint8>(EEnemyStates::PhaseTransition));
		// Create phase component
	}
}


void ABoss::ActivateSecondPhase()
{
	bSecondPhase = true;
	SetCanTakeDamage(true);
	StatsComp->SetStatValue(EStats::PhysicalStrength, StatsComp->GetStatValue(EStats::PhysicalStrength) * DamageMultiplier);
}


float ABoss::GetAttackAnimReductionTime() const
{
	if (!bSecondPhase) return 0;
	return AttackAnimReductionTime;
}


void ABoss::SetCanTakeDamage(const bool CanTakeDamage){bCanTakeDamage = CanTakeDamage;}

bool ABoss::IsSecondPhaseActive() const{return bSecondPhase;}

bool ABoss::GetCanTakeDamage() const{return bCanTakeDamage;}

FText ABoss::GetBossName() const{return BossName;}