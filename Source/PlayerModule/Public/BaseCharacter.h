// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"

#include "WeaponBase.h"
#include "ActorDamageComponent.h"

#include "BaseCharacter.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWeaponEquipSignature, AWeaponBase* const, Weapon);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWeaponHolsterSignature, AWeaponBase* const, Weapon);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWeaponDropSignature, AWeaponBase* const, Weapon);

class UInputAction;
struct FInputActionValue;

UCLASS(config = Game)
class PLAYERMODULE_API ABaseCharacter : public ACharacter
{
	GENERATED_BODY()

	//////////////////////////////////////////////////////////////////////////
	// Components

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	class USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
	class UCameraComponent* FollowCamera;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Damage, meta = (AllowPrivateAccess = "true"))
	class UActorDamageComponent* DamageComponent;

	//////////////////////////////////////////////////////////////////////////
	// Input

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	class UInputMappingContext* DefaultMappingContext;

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* LookAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* AimAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* ShootAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* ReloadAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* EquipPrimaryAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
	UInputAction* EquipSecondaryAction;

	//////////////////////////////////////////////////////////////////////////
	// State Data

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "State Data", meta = (AllowPrivateAccess = "true"))
	bool bInCombat = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "State Data", meta = (AllowPrivateAccess = "true"))
	bool bIsAiming = false;

	//////////////////////////////////////////////////////////////////////////
	// Animation

	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	TSubclassOf<UAnimInstance> UnarmedAnimBlueprint;

public:
	ABaseCharacter();

	UFUNCTION(BlueprintCallable)
	void PickUpWeapon(AWeaponBase* const Weapon) const;

	UFUNCTION(BlueprintCallable)
	void SwapWeapon() const;

	UFUNCTION(BlueprintCallable, BlueprintPure = false, meta = (ExpandBoolAsExecs = "ReturnValue"))
	bool TryGetWeaponInSocket(AWeaponBase*& OutWeapon, FName SocketName) const;

	//////////////////////////////////////////////////////////////////////////
	// Getters

	const bool IsInCombat() const { return bInCombat; }
	const bool IsAiming() const { return bIsAiming; }

	const class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }
	const class UCameraComponent*	 GetFollowCamera() const { return FollowCamera; }

	AWeaponBase* GetWeaponInSocket(const FName& SocketName) const;
	const FName& GetSocketNameForWeapon(const AWeaponBase& Weapon) const;

	UAnimInstance* GetAnimInstance() const;

	UPROPERTY(BlueprintAssignable)
	FOnWeaponEquipSignature OnWeaponEquip;

	UPROPERTY(BlueprintAssignable)
	FOnWeaponHolsterSignature OnWeaponHoster;

	UPROPERTY(BlueprintAssignable)
	FOnWeaponDropSignature OnWeaponDrop;

public:
	void StartSprint(const bool StartSprint);

protected:
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void Aim(const FInputActionValue& Value);
	void Shoot(const FInputActionValue& Value);
	void Reload(const FInputActionValue& Value);

	void Sprint(const FInputActionValue& Value);

	void EquipPrimary(const FInputActionValue& Value);
	void EquipSecondary(const FInputActionValue& Value);

	virtual float InternalTakePointDamage(float Damage, FPointDamageEvent const& PointDamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

	// APawn interface
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// To add mapping context
	virtual void BeginPlay();

	virtual void Tick(float DeltaTime) override;

	void EquipWeapon(AWeaponBase& Weapon) const;
	void HolsterWeapon(AWeaponBase& Weapon) const;
	void DropWeapon(AWeaponBase& Weapon) const;

	void AttachWeaponToSocket(AWeaponBase& Weapon, const FName& SocketName) const;

	//////////////////////////////////////////////////////////////////////////
	// Movement

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	float BaseWalkSpeed = 110.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	float BaseRunSpeed = 320.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	float CombatWalkSpeed = 250.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	float CombatRunSpeed = 500.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	float AimingWalkSpeed = 160.f;

	//////////////////////////////////////////////////////////////////////////
	// Camera

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Camera")
	float DefaultSpringArmLength = 180.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Camera")
	float AimingSpringArmLength = 100.f;

private:
	UFUNCTION()
	void AnimMontageStarted(UAnimMontage* Montage);

	UFUNCTION()
	void AnimMontageFinished(UAnimMontage* Montage, bool bInterrupted);

	void OnDeath(AActor* const DeathSource);

	float DesiredSpringArmLength = 0.0f;

public:
	static const FName PrimaryWeaponSocket;
	static const FName SecondaryWeaponSocket;
	static const FName EquippedWeaponSocket;
};
