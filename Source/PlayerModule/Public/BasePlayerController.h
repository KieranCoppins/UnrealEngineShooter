// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InteractableActor.h"
#include "Kismet/GameplayStatics.h"

#include "BasePlayerController.generated.h"

class UInputAction;
struct FInputActionValue;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnKilledActor, AActor* const, ActorKilled);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDamagedActor, AActor* const, ActorDamaged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGrenadeCountChanged);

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

	UFUNCTION(BlueprintCallable)
	bool PickupGrenade();

	UFUNCTION(BlueprintCallable)
	uint8 GetGrenades() const { return Grenades; }

	UPROPERTY(BlueprintAssignable)
	FOnKilledActor OnKilledActor;

	UPROPERTY(BlueprintAssignable)
	FOnDamagedActor OnDamagedActor;

	UPROPERTY(BlueprintAssignable, Category = Grenade)
	FOnGrenadeCountChanged OnGrenadeCountChanged;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Grenade)
	float GrenadeThrowForce = 1000.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Grenade)
	uint8 MaxGrenades = 4;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Grenade)
	FPredictProjectilePathResult GrenadeAimResult;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Grenade)
	TSubclassOf<AActor> GrenadeAreaVisualiser;

protected:
	virtual void OnPossess(APawn* InPawn) override;
	virtual void Tick(float DeltaSeconds) override;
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

	UFUNCTION()
	void OnPossessedPawnTakePointDamage(AActor* DamagedActor, float Damage, AController* InstigatedBy, FVector HitLocation, UPrimitiveComponent* FHitComponent, FName BoneName, FVector ShotFromDirection, const UDamageType* DamageType, AActor* DamageCauser);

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

	UPROPERTY(EditAnywhere, Category = Feedback, meta = (AllowPrivateAccess = "true"))
	UForceFeedbackEffect* ImpactFeedback;

	UPROPERTY(EditAnywhere, Category = Cinematics, meta = (AllowPrivateAccess = "true"))
	TSubclassOf<UCameraShakeBase> LowHealthCameraShake;

	class ABaseCharacter* PossessedCharacter;

	TArray<AInteractableActor*> Interactables;

	FVector CalculateGrenadeThrowVelocity() const;

	/**
	 * We are going to store grenades inside the controller, this is because the AI will
	 * not have a grenade ammo count and will be able to throw grenades as they wish
	 * only the player is concerned with how many grenades they have.
	 *
	 * Also, since we are only having one type of grenade, we can just use a float to store
	 * the amount of grenades the player has. Unlike weapons, where we have different types and
	 * ammo count on an individual gun is important.
	 */
	uint8 Grenades = 2;

	AActor*			  GrenadeAreaVisualiserInstance;
	UCameraShakeBase* LowHealthCameraShakeInstance;
};
