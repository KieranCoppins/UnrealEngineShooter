// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InteractableActor.h"

#include "BasePlayerController.generated.h"

class UInputAction;
struct FInputActionValue;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnKilledActor, AActor* const, ActorKilled);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDamagedActor, AActor* const, ActorDamaged);

/**
 *
 */
UCLASS()
class PLAYERMODULE_API ABasePlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ABasePlayerController();

	UFUNCTION(BlueprintCallable)
	bool GetWeaponFireTargetLocation(FVector& OutTargetLocation) const;

	UFUNCTION(BlueprintCallable)
	void AddInteractable(AInteractableActor* Item);

	UFUNCTION(BlueprintCallable)
	void RemoveInteractable(AInteractableActor* Item);

	UFUNCTION(BlueprintCallable)
	AInteractableActor* GetFocusedInteractable() const;

	UPROPERTY(BlueprintAssignable)
	FOnKilledActor OnKilledActor;

	UPROPERTY(BlueprintAssignable)
	FOnDamagedActor OnDamagedActor;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = PlayerStats)
	float GrenadeThrowForce = 1000.f;

protected:
	virtual void OnPossess(APawn* InPawn) override;
	virtual void SetupInputComponent() override;

private:
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void Aim(const FInputActionValue& Value);
	void Shoot(const FInputActionValue& Value);
	void Reload(const FInputActionValue& Value);
	void Sprint(const FInputActionValue& Value);
	void Jump(const FInputActionValue& Value);
	void StopJumping(const FInputActionValue& Value);
	void EquipPrimary(const FInputActionValue& Value);
	void EquipSecondary(const FInputActionValue& Value);
	void Interact(const FInputActionValue& Value);
	void SwapShoulder(const FInputActionValue& Value);
	void Crouch(const FInputActionValue& Value);
	void AimGrenade(const FInputActionValue& Value);
	void ThrowGrenade(const FInputActionValue& Value);

	//////////////////////////////////////////////////////////////////////////
	// Input

	UPROPERTY(EditAnywhere, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputMappingContext* DefaultMappingContext;

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* LookAction;

	UPROPERTY(EditAnywhere, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* SprintAction;

	UPROPERTY(EditAnywhere, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* AimAction;

	UPROPERTY(EditAnywhere, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* ShootAction;

	UPROPERTY(EditAnywhere, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* ReloadAction;

	UPROPERTY(EditAnywhere, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* EquipPrimaryAction;

	UPROPERTY(EditAnywhere, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* EquipSecondaryAction;

	UPROPERTY(EditAnywhere, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* InteractAction;

	UPROPERTY(EditAnywhere, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* SwapShoulderAction;

	UPROPERTY(EditAnywhere, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* CrouchAction;

	UPROPERTY(EditAnywhere, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* GrenadeAction;

	class ABaseCharacter* PossessedCharacter;

	TArray<AInteractableActor*> Interactables;
};
