
#pragma once

#include "CoreMinimal.h"
#include "Minion.h"
#include "Minion_Elemental.generated.h"


class UEnemyProjectileComponent;
class UBoxComponent;

UCLASS()
class COURSE_ARPG_API AMinion_Elemental : public AMinion
{
	GENERATED_BODY()

public:

	AMinion_Elemental();

	virtual void Attack() override;
	
protected:

	virtual void HandleDeath() override;
	
	virtual void LoadConfigData() override;
	
private:

	UPROPERTY(EditAnywhere)
	UStaticMeshComponent* MeshComp;
	
	UPROPERTY(EditAnywhere)
	UParticleSystemComponent* ParticleEffect;

	UPROPERTY(EditAnywhere)
	UNiagaraComponent* NiagaraEffect;
	
	UPROPERTY(EditAnywhere)
	UParticleSystem* DeathParticleClass;
	
};
