
#include "Characters/Enemy/EnemyController.h"
#include "BrainComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Characters/Enemy/EnemyCharacter.h"
#include "Characters/Player/ARPG_PlayerController.h"
#include "Interfaces/MainPlayer.h"


void AEnemyController::BeginPlay()
{
	Super::BeginPlay();
	if (AARPG_PlayerController* PC = Cast<AARPG_PlayerController>(GetWorld()->GetFirstPlayerController()))
	{
		PC->OnPlayerDiedDelegate.AddUObject(this, &AEnemyController::HandlePlayerDeath);
	}
}


void AEnemyController::OnPossess(APawn* aPawn)
{
	Super::OnPossess(aPawn);
	OwnerRef = Cast<AEnemyCharacter>(aPawn);
	if (!OwnerRef) return;
	OwnerRef->SetController(this);
	TrySetupAI();
}


void AEnemyController::TrySetupAI()
{
	if (OwnerRef && OwnerRef->IsConfigLoaded()) SetupAI();
}


void AEnemyController::SetupAI()
{
	if (!OwnerRef || bIsBehaviourTreeSetUp) return;
	if (RunBehaviorTree(OwnerRef->GetBehaviorTree()))
	{
		BC = GetBlackboardComponent();
		if (BC)
		{
			UE_LOG(LogTemp, Warning, TEXT("%s"), *OwnerRef->GetName())
			BC->SetValueAsVector(TEXT("StartLocation"), OwnerRef->GetActorLocation());
			BC->SetValueAsRotator(TEXT("StartRotation"), OwnerRef->GetActorRotation());
			const EEnemyStates InitialState = OwnerRef->GetInitialState();
			BC->SetValueAsEnum(TEXT("CurrentState"), static_cast<uint8>(InitialState));
			if (InitialState == EEnemyStates::Patrol) BC->SetValueAsBool(TEXT("IsPatrolling"), true);
			bIsBehaviourTreeSetUp = true;
		}
	}
}


void AEnemyController::DetectPawn(APawn* DetectedPawn, APawn* PawnToDetect, EEnemyStates NewEnemyState)
{
	if (BC)
	{
		EEnemyStates CurrentState = static_cast<EEnemyStates>(BC->GetValueAsEnum(TEXT("CurrentState")));
		if (DetectedPawn != PawnToDetect || (CurrentState != EEnemyStates::Patrol
			&& CurrentState != EEnemyStates::GoingBack
			&& CurrentState != EEnemyStates::Idle)) return;

		if (CurrentState == EEnemyStates::Patrol) BC->SetValueAsBool(TEXT("IsPatrolling"), false);
		if (CurrentState == EEnemyStates::GoingBack) BC->SetValueAsBool(TEXT("IsGoingBack"), false);
		BC->SetValueAsEnum(TEXT("CurrentState"), static_cast<uint8>(NewEnemyState));
	}
}


void AEnemyController::HandleDeath()
{
	if (!OwnerRef) return;
	if (OwnerRef->GetBehaviorTree())
	{
		if (UBrainComponent* BrainComp = GetBrainComponent())
		{
			BrainComp->StopLogic("Defeated");
		}
	}
		
	if (IMainPlayer* PlayerRef = GetWorld()->GetFirstPlayerController()->GetPawn<IMainPlayer>())
	{
		PlayerRef->EndLockonWithActor(OwnerRef);
		PlayerRef->GiveRewardXP(OwnerRef->GetXP());
	}
	OwnerRef = nullptr;
	UnPossess();
}


void AEnemyController::HandlePlayerDeath()
{
	if (BC) BC->SetValueAsEnum(TEXT("CurrentState"), static_cast<uint8>(EEnemyStates::GameOver));
}
