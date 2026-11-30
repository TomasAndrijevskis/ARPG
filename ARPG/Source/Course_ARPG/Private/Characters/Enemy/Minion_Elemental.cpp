
#include "Characters/Enemy/Minion_Elemental.h"
#include "AIController.h"
#include "BrainComponent.h"
#include "NiagaraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/CombatComponent_LongRange.h"
#include "Interfaces/MainPlayer.h"
#include "Kismet/GameplayStatics.h"
#include "Particles/ParticleSystemComponent.h"


AMinion_Elemental::AMinion_Elemental()
{
	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh Component"));
	MeshComp ->SetupAttachment(RootComponent);
	
	ParticleEffect = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("Particle Effect"));
	ParticleEffect ->SetupAttachment(RootComponent);

	NiagaraEffect = CreateDefaultSubobject<UNiagaraComponent>(TEXT("Niagara Effect"));
	NiagaraEffect ->SetupAttachment(RootComponent);

	RangeComp = CreateDefaultSubobject<UCombatComponent_LongRange>(TEXT("Range Component"));
}


void AMinion_Elemental::HandleDeath()
{
	if (GetAIController()) GetAIController()->GetBrainComponent()->StopLogic("Defeated");
	FindComponentByClass<UCapsuleComponent>()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
	IMainPlayer* MainPlayerInterfaceRef = GetWorld()->GetFirstPlayerController()->GetPawn<IMainPlayer>();
	if (!MainPlayerInterfaceRef) return;
	MainPlayerInterfaceRef->EndLockonWithActor(this);
	GiveRewardXP();
	OnEnemyDiedDelegate.Broadcast(this);
	if (DeathParticleClass)
		UGameplayStatics::SpawnEmitterAtLocation(this, DeathParticleClass,GetActorLocation(), FRotator::ZeroRotator, FVector3d(1.f, 1.f, 1.f), true );
	Destroy();
}


void AMinion_Elemental::Attack()
{
	if (RangeComp) RangeComp->SpawnProjectile();
}
