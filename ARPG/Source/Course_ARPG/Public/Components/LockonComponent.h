
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "LockonComponent.generated.h"


class UCharacterMovementComponent;
class USpringArmComponent;

DECLARE_MULTICAST_DELEGATE_OneParam(FOnUpdatedTarget, AActor*);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class COURSE_ARPG_API ULockonComponent : public UActorComponent
{
	GENERATED_BODY()


public:	
	
	ULockonComponent();

	void EndLockon();

	bool IsLocked() const;

	UFUNCTION()
	void ToggleLockon();
	
	void EndLockonWithActor(AActor* ActorRef);

	UPROPERTY()
	AActor* CurrentTargetActor;
	
	FOnUpdatedTarget OnUpdatedTargetDelegate;
	
protected:
	
	virtual void BeginPlay() override;

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION()
	void StartLockon(const float Radius);
	
	UPROPERTY(EditAnywhere)
	float BreakDistance = 1500.f;

	UPROPERTY(EditDefaultsOnly)
	float AcceptDistance = 1500.f;
	
private:

	UPROPERTY()
	ACharacter* OwnerRef;

	UPROPERTY()
	APlayerController* Controller;

	UPROPERTY()
	UCharacterMovementComponent* MovementComponent;

	UPROPERTY()
	USpringArmComponent* SpringArmComponent;

	bool bIsLocked = false;
};
