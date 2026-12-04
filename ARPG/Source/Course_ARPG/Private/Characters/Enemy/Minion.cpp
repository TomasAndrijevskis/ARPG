
#include "Characters/Enemy/Minion.h"
#include "Data/EStats.h"
#include "Components/StatsComponent.h"
#include "Components/WidgetComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "UI/MinionHealthBar.h"


AMinion::AMinion()
{
	PrimaryActorTick.bCanEverTick = true;
	HealthBarWidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("HealthBarWidget"));
	HealthBarWidgetComponent->SetupAttachment(GetRootComponent());
}


void AMinion::BeginPlay()
{
	Super::BeginPlay();
	CreateHealthWidget();
}


void AMinion::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	APlayerCameraManager* CameraManager = UGameplayStatics::GetPlayerCameraManager(GetWorld(), 0);
	if (!CameraManager) return;
	USceneComponent* TransformComp = CameraManager->GetTransformComponent();
	if (!TransformComp) return;
	const FVector TargetLocation = TransformComp->GetComponentLocation();
	const FVector CurrentLocation = HealthBarWidgetComponent->GetComponentLocation();
	const FRotator NewRotation = UKismetMathLibrary::FindLookAtRotation(CurrentLocation, TargetLocation);
	HealthBarWidgetComponent->SetWorldRotation(NewRotation);
}


void AMinion::CreateHealthWidget()
{
	if (HealthBarWidgetClass)
	{
		HealthBarWidgetComponent->SetWidgetClass(HealthBarWidgetClass);
		HealthBarWidgetComponent->SetCastShadow(false);
		HealthBarWidgetRef = Cast<UMinionHealthBar>(HealthBarWidgetComponent->GetWidget());
		if (HealthBarWidgetRef)
		{
			HealthBarWidgetRef->SetHealth(StatsComp->GetStatPercentage(EStats::Health, EStats::MaxHealth));
			StatsComp->OnHealthPercentUpdateDelegate.AddUObject(HealthBarWidgetRef, &UMinionHealthBar::SetHealth);
		}
	}
}