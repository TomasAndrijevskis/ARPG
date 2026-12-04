
#pragma once

#include "CoreMinimal.h"
#include "InputAction.h"
#include "Engine/DataAsset.h"
#include "DA_InputActions.generated.h"


UCLASS()
class COURSE_ARPG_API UDA_InputActions : public UDataAsset
{
	GENERATED_BODY()

public:
	
	UPROPERTY(EditDefaultsOnly)
	UInputAction* IA_Attack;

	UPROPERTY(EditDefaultsOnly)
	UInputAction* IA_Move;

	UPROPERTY(EditDefaultsOnly)
	UInputAction* IA_Look;

	UPROPERTY(EditDefaultsOnly)
	UInputAction* IA_Roll;

	UPROPERTY(EditDefaultsOnly)
	UInputAction* IA_Lockon;

	UPROPERTY(EditDefaultsOnly)
	UInputAction* IA_Sprint;

	UPROPERTY(EditDefaultsOnly)
	UInputAction* IA_Block;

	UPROPERTY(EditDefaultsOnly)
	UInputAction* IA_Interact;

	UPROPERTY(EditDefaultsOnly)
	UInputAction* IA_PauseMenu;

	//For testing
	UPROPERTY(EditDefaultsOnly)
	UInputAction* IA_AddXP;

	UPROPERTY(EditDefaultsOnly)
	UInputAction* IA_TakeDamage;
};
