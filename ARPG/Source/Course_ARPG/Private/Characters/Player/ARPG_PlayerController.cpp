
#include "Characters/Player/ARPG_PlayerController.h"
#include "Characters/Player/MainCharacter_Base.h"
#include "Gamemode/ARPG_GameMode.h"
#include "Helpers/TeleportSubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "SaveGame/ARPG_GameInstance.h"
#include "UI/HUD_Base.h"
#include "EnhancedInputSubsystems.h"
#include "Data/DA_InputActions.h"
#include  "EnhancedInputComponent.h"


void AARPG_PlayerController::BeginPlay()
{
	Super::BeginPlay();
	this->SetShowMouseCursor(false);
	FInputModeGameOnly InputMode;
	this->SetInputMode(InputMode);

	if (const ULocalPlayer* LocalPlayer = this->GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer))
		{
			if (DefaultMappingContext)
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}
	}
}


void AARPG_PlayerController::OnPossess(APawn* aPawn)
{
	Super::OnPossess(aPawn);
	PlayerRef = Cast<AMainCharacter_Base>(aPawn);
	GameInstanceRef = Cast<UARPG_GameInstance>(GetWorld()->GetGameInstance());
	if (!GameInstanceRef || !PlayerRef) return;
	if (UTeleportSubsystem* SubSystem = GameInstanceRef->GetSubsystem<UTeleportSubsystem>())
	{
		SubSystem->OnPlayerTeleportRequestDelegate.AddUObject(this, &AARPG_PlayerController::OnPlayerRequestedTeleport);
	}
	HandleGameLoad();
}


void AARPG_PlayerController::HandleGameLoad()
{
	UE_LOG(LogTemp, Error, TEXT("handle game load"));
	if (!GameInstanceRef) return;
	UE_LOG(LogTemp, Error, TEXT("game instance exists"));
	GameInstanceRef->InitializeGameInstance();
	const FString SlotName = GameInstanceRef->GetSlotName();
	if (GameInstanceRef->CheckSlot(SlotName) && !GameInstanceRef->bIsFirstLoad) GameInstanceRef->HandleGameLoad();
	else
	{
		PlayerRef->HandleDefaultAttributes();
		GameInstanceRef->SaveAll();
	}
}


void AARPG_PlayerController::CreateHUD()
{
	HUD = Cast<AHUD_Base>(GetHUD());
	if (HUD)
	{
		HUD->AssignPlayerRef();
		HUD->CreatePlayerWidget();
		HUD->CreateGameMenuWidgets();
		if (PlayerRef)
		{
			PlayerRef->OnAttributesResetDelegate.AddUObject(HUD, &AHUD_Base::ResetAttributesWidget);
			PlayerRef->OnAbilitiesResetDelegate.AddUObject(HUD, &AHUD_Base::ResetAbilityWidget);
		}
	}
}


void AARPG_PlayerController::HandleDeath()
{
	if (!HUD || !PlayerRef) return;
	OnPlayerDiedDelegate.Broadcast();
	HUD->CreateDeathWidget();
	PlayerRef->PlayDeathAnimation();
	DisableInput(this);
}


void AARPG_PlayerController::OnDeathAnimationFinished()
{
	const FString LevelName = UGameplayStatics::GetCurrentLevelName(this, true);
	UGameplayStatics::OpenLevel(this, FName(*LevelName));
}


void AARPG_PlayerController::HandleBonfireInteraction(const FSpawnPoint& LastSpawnPoint)
{
	if (!PlayerRef || !GameInstanceRef) return;
	GameInstanceRef->SavePlayerLocation(LastSpawnPoint);
	HUD->ToggleBonfireWidget();
	if (PlayerRef->IsPlayerLockedOnEnemy()) PlayerRef->EndPlayerLockOnEnemy();
	
}


void AARPG_PlayerController::HandleBonfireWidgetQuit()
{
	FOnBonfireInteractionFinishedDelegate.Broadcast();
	HUD->ToggleBonfireWidget();
	AARPG_GameMode* GameMode = Cast<AARPG_GameMode>(GetWorld()->GetAuthGameMode());
	if (!GameMode) return;
	GameMode->SpawnEnemies();
}


void AARPG_PlayerController::HandleMagicalCubeInteraction()
{
	if (!PlayerRef || !GameInstanceRef) return;
	HUD->ToggleResetWidget();
}


void AARPG_PlayerController::HandleEnchantmentSphereInteraction()
{
	if (!PlayerRef || !GameInstanceRef) return;
	HUD->ToggleEnchantmentWidget();
}


void AARPG_PlayerController::Interact()
{
	if (!CurrentInteractable.IsValid()) return;
	CurrentInteractable.Get()->OnInteract();
}


void AARPG_PlayerController::LoadToMainMenu()
{
	GameInstanceRef->SaveAll();
	UGameplayStatics::OpenLevel(GetWorld(), TEXT("MainMenu"));
}


void AARPG_PlayerController::HandleGamePause(const bool bIsGamePaused)
{
	SetShowMouseCursor(bIsGamePaused);
	bEnableClickEvents = bIsGamePaused;
	bEnableMouseOverEvents = bIsGamePaused;
	bIsGamePaused ? SetInputMode(FInputModeGameAndUI()) : SetInputMode(FInputModeGameOnly());
	UGameplayStatics::SetGamePaused(GetWorld(), bIsGamePaused);
}


void AARPG_PlayerController::OnPlayerRequestedTeleport()
{
	SetPlayerInputEnabled(false);
	HandleGamePause(false);
}


void AARPG_PlayerController::SetPlayerInputEnabled(const bool IsEnabled)
{
	IsEnabled ? this->EnableInput(this) : this->DisableInput(this);
}


void AARPG_PlayerController::OnWidgetClosed()
{
	HandleGamePause(false);
	GameInstanceRef->SaveAll();
}


void AARPG_PlayerController::OnWidgetOpened()
{
	HandleGamePause(true);
	GameInstanceRef->SaveAll();
}


void AARPG_PlayerController::TogglePauseWidget()
{
	if (HUD) HUD->TogglePauseWidget();
}


void AARPG_PlayerController::RemovePauseMenu()
{
	HandleGamePause(false);
}


void AARPG_PlayerController::SaveBeforeQuit()
{
	GameInstanceRef->SaveAll();
	QuitGame();
}


void AARPG_PlayerController::QuitGame() const
{
	UKismetSystemLibrary::QuitGame(GetWorld(), UGameplayStatics::GetPlayerController(GetWorld(), 0), EQuitPreference::Quit, false);
}


void AARPG_PlayerController::SetInteractable(IInteractable* InteractableRef)
{
	CurrentInteractable = InteractableRef;
}




void AARPG_PlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	if (InputActions)
	{
		if (UEnhancedInputComponent* InputComp = Cast<UEnhancedInputComponent>(InputComponent))
		{
			if (InputActions->IA_Move)
			{
				InputComp->BindAction(InputActions->IA_Move, ETriggerEvent::Triggered, this, &AARPG_PlayerController::HandleMovement);
			}
			if (InputActions->IA_Look)
			{
				InputComp->BindAction(InputActions->IA_Look, ETriggerEvent::Triggered, this, &AARPG_PlayerController::HandleCamera);
			}
			if (InputActions->IA_Roll)
			{
				InputComp->BindAction(InputActions->IA_Roll, ETriggerEvent::Started, this, &AARPG_PlayerController::HandleRoll);
			}
			if (InputActions->IA_Attack)
			{
				InputComp->BindAction(InputActions->IA_Attack, ETriggerEvent::Triggered, this, &AARPG_PlayerController::HandleAttack);
			}
			if (InputActions->IA_Lockon)
			{
				InputComp->BindAction(InputActions->IA_Lockon, ETriggerEvent::Started, this, &AARPG_PlayerController::HandleLockon);
			}
			if (InputActions->IA_Block)
			{
				InputComp->BindAction(InputActions->IA_Block, ETriggerEvent::Started, this, &AARPG_PlayerController::HandleBlock);
				InputComp->BindAction(InputActions->IA_Block, ETriggerEvent::Completed, this, &AARPG_PlayerController::HandleBlock);
			}
			if (InputActions->IA_Sprint)
			{
				InputComp->BindAction(InputActions->IA_Sprint, ETriggerEvent::Triggered, this, &AARPG_PlayerController::HandleSprint);
				InputComp->BindAction(InputActions->IA_Sprint, ETriggerEvent::Completed, this, &AARPG_PlayerController::HandleSprint);
			}
			if (InputActions->IA_PauseMenu)
			{
				InputComp->BindAction(InputActions->IA_PauseMenu, ETriggerEvent::Started, this, &AARPG_PlayerController::TogglePauseWidget);
			}
			if (InputActions->IA_Interact)
			{
				InputComp->BindAction(InputActions->IA_Interact, ETriggerEvent::Started, this, &AARPG_PlayerController::Interact);
			}
			//Test
			if (InputActions->IA_TakeDamage)
			{
				InputComp->BindAction(InputActions->IA_TakeDamage, ETriggerEvent::Started, this, &AARPG_PlayerController::HandleTakeDamage);
			}
			if (InputActions->IA_AddXP)
			{
				InputComp->BindAction(InputActions->IA_AddXP, ETriggerEvent::Started, this, &AARPG_PlayerController::HandleAddXP);
			}
		}
	}
}


void AARPG_PlayerController::HandleMovement(const FInputActionValue& Value)
{
	if (!PlayerRef) return;
	FVector2D MoveValue = Value.Get<FVector2D>();
	PlayerRef->HandleForwardMovementInput(MoveValue.Y);
	PlayerRef->HandleSideMovementInput(MoveValue.X);
}


void AARPG_PlayerController::HandleCamera(const FInputActionValue& Value)
{
	FVector2D LookValue = Value.Get<FVector2D>();
	this->AddYawInput(LookValue.X);
	this->AddPitchInput(LookValue.Y);
}


void AARPG_PlayerController::HandleRoll()
{
	if (!PlayerRef) return;
	PlayerRef->Roll();
}


void AARPG_PlayerController::HandleAttack()
{
	if (!PlayerRef) return;
	PlayerRef->Attack();
}


void AARPG_PlayerController::HandleLockon()
{
	if (!PlayerRef) return;
	PlayerRef->Lockon();
}


void AARPG_PlayerController::HandleSprint(const FInputActionValue& Value)
{
	if (!PlayerRef) return;
	PlayerRef->Sprint(Value.Get<bool>());
}


void AARPG_PlayerController::HandleBlock(const FInputActionValue& Value)
{
	if (!PlayerRef) return;
	PlayerRef->Block(Value.Get<bool>());
}


void AARPG_PlayerController::HandleAddXP()
{
	if (!PlayerRef) return;
	PlayerRef->AddXP();
}

void AARPG_PlayerController::HandleTakeDamage()
{
	if (!PlayerRef) return;
	PlayerRef->TakeDamage();
}
