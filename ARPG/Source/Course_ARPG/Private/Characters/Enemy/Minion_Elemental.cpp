
#include "Characters/Enemy/Minion_Elemental.h"
#include "NiagaraComponent.h"
#include "Components/CombatComponent_LongRange.h"
#include "Data/Characters/EnemyCharacterConfiguration.h"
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
	Super::HandleDeath();
	if (DeathParticleClass)
	{
		UGameplayStatics::SpawnEmitterAtLocation(this, DeathParticleClass, GetActorLocation(),
			FRotator::ZeroRotator, FVector3d(1.f, 1.f, 1.f), true );
	}
}

void AMinion_Elemental::LoadConfigData()
{
	if (!CharacterData) return;
	if (CharacterData->DeathParticleClass) DeathParticleClass = CharacterData->DeathParticleClass;
	Super::LoadConfigData();
}


void AMinion_Elemental::Attack()
{
	if (RangeComp) RangeComp->SpawnProjectile();
}
