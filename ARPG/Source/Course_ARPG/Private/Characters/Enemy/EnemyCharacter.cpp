
#include "Characters/Enemy/EnemyCharacter.h"
#include "Characters/Enemy/EnemyController.h"
#include "Data/EStats.h"
#include "Characters/Player/MainCharacter_Base.h"
#include "Combat/DamageTypes.h"
#include "Components/CapsuleComponent.h"
#include "Components/CombatComponent_CloseRange.h"
#include "Components/CombatComponent_LongRange.h"
#include "Components/SphereComponent.h"
#include "Components/StatsComponent.h"
#include "Components/StatusEffectHelpers/FireEffectManager.h"
#include "Components/StatusEffectHelpers/IceEffectManager.h"
#include "Components/StatusEffectHelpers/PoisonEffectManager.h"
#include "Data/Characters/EnemyCharacterConfiguration.h"
#include "Kismet/GameplayStatics.h"
#include "Perception/PawnSensingComponent.h"
#include "UI/EnemyHealthBar.h"


AEnemyCharacter::AEnemyCharacter()
{
	FireStatusEffectManager = CreateDefaultSubobject<UFireEffectManager>(TEXT("Fire Effects Manager"));
	IceStatusEffectManager = CreateDefaultSubobject<UIceEffectManager>(TEXT("Ice Effects Manager"));
	PoisonStatusEffectManager = CreateDefaultSubobject<UPoisonEffectManager>(TEXT("Poison Effects Manager"));
	BlockingSphere = CreateDefaultSubobject<USphereComponent>(TEXT("Blocking Sphere"));
	BlockingSphere->SetupAttachment(GetRootComponent());
}


void AEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	StatsComp->OnZeroHealthDelegate.AddUObject(this, &AEnemyCharacter::HandleDeath);
	OnTakeAnyDamage.AddDynamic(this, &AEnemyCharacter::ReceiveDamage);
	SetResistances();
	if (BlockingSphere)
	{
		BlockingSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
		BlockingSphere->SetCollisionResponseToChannel(CollisionChannel, ECR_Block);
	}

	MeleeComp = FindComponentByClass<UCombatComponent_CloseRange>();
	RangeComp = FindComponentByClass<UCombatComponent_LongRange>();
}


void AEnemyCharacter::LoadConfigData()
{
	Super::LoadConfigData();
	if (!CharacterData) return;
	if (!CharacterData->DeathAnim.IsNull()) DeathAnimMontage = CharacterData->DeathAnim.LoadSynchronous();
	if (CharacterData->DamageType) BaseAttackDamageType = CharacterData->DamageType;
	if (CharacterData->CollisionChannel) CollisionChannel = CharacterData->CollisionChannel;
	if (CharacterData->BehaviorTree) BehaviorTree = CharacterData->BehaviorTree;
	if (CharacterData->HealthBarWidgetClass) HealthBarWidgetClass = CharacterData->HealthBarWidgetClass;
	InitialState = CharacterData->InitialState;
	RewardXP = CharacterData->RewardXP;
	bRandomAttacks = CharacterData->bRandomAttacks;
	OnDataLoaded();
}


void AEnemyCharacter::OnDataLoaded()
{
	if (EnemyController) EnemyController->SetupAI();
}


void AEnemyCharacter::HandleDeath()
{
	float DeathAnimDuration = 0.f;
	if (DeathAnimMontage) DeathAnimDuration = PlayAnimMontage(DeathAnimMontage);
	 
	if (AEnemyController* EC = Cast<AEnemyController>(GetController()))
	{
		EC->HandleDeath();
	}
	FindComponentByClass<UCapsuleComponent>()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	OnEnemyDiedDelegate.Broadcast(this);
	FTimerHandle DestroyTimerHandle;
	GetWorld()->GetTimerManager().SetTimer(DestroyTimerHandle, this, &AEnemyCharacter::FinishedDeathAnim, DeathAnimDuration, false);
}


void AEnemyCharacter::FinishedDeathAnim()
{
	Destroy();
}


void AEnemyCharacter::CreateStatusEffectIcon(UTexture2D* Icon, UStatusEffectsComponent* StatusEffectsCompRef)
{
	HealthBarWidgetRef->CreateStatusEffectIcon(Icon, StatusEffectsCompRef);
}


void AEnemyCharacter::ChangeHealthBarColor(bool IsMarked)
{
	HealthBarWidgetRef->SetHealthBarColor(IsMarked);
}


void AEnemyCharacter::ReceiveDamage(AActor* DamagedActor, const float Damage, const class UDamageType* DamageType, class AController* InstigatedBy, AActor* DamageCauser)
{
	AActor* SafeCauser = IsValid(DamageCauser) ? DamageCauser : nullptr;
	if (Cast<AEnemyCharacter>(SafeCauser)) return;
	float FinalDamage = StatsComp->CalculateFinalReceivedDamage(Damage,GetResistanceStatValue(DamageType));
	UE_LOG(LogTemp, Warning, TEXT("Enemy received: %f"), FinalDamage);
	StatsComp->OnReduceHealthRequestDelegate.Broadcast(FinalDamage, this, SafeCauser);
}


void AEnemyCharacter::SetResistances()
{
	FireStatusEffectManager->OnResistanceChangedDelegate.Broadcast(StatsComp->GetStatValue(EStats::FireDmgResistance));
	IceStatusEffectManager->OnResistanceChangedDelegate.Broadcast(StatsComp->GetStatValue(EStats::IceDmgResistance));
	PoisonStatusEffectManager->OnResistanceChangedDelegate.Broadcast(StatsComp->GetStatValue(EStats::PoisonDmgResistance));
}


float AEnemyCharacter::GetSightRadius() const
{
	if (UPawnSensingComponent* SensingComp = FindComponentByClass<UPawnSensingComponent>()) return SensingComp->SightRadius;
	return 0;
}


float AEnemyCharacter::GetResistanceStatValue(const UDamageType* DamageType)
{
	if (!DamageType) return 0;
	const UDamageTypeBase* DT = Cast<UDamageTypeBase>(DamageType);
	if (!DT) return 0;
	return StatsComp->GetStatValue(DT->GetResistanceStat());
}


FVector AEnemyCharacter::GetTargetLocation(float DefaultSpawnDistance)
{
	if (const APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0))
	{
		return Player->GetActorLocation();
	}
	return GetActorLocation();
}


float AEnemyCharacter::GetPhysicalDamage(){return StatsComp->GetStatValue(EStats::PhysicalStrength);}

float AEnemyCharacter::GetMagicalDamage() const{return StatsComp->GetStatValue(EStats::MagicalStrength);}

float AEnemyCharacter::GetMeleeRange() const{return StatsComp->GetStatValue(EStats::MeleeRange);}

float AEnemyCharacter::GetRangeDistance() const{return StatsComp->GetStatValue(EStats::RangeDistance);}

float AEnemyCharacter::GetElementalDamageModificator() const{return StatsComp->GetStatValue(EStats::ElementalDamageModificator);}
