// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Logging/LogMacros.h"
#include "Components/SplineComponent.h"
#include "GenericTeamAgentInterface.h"
#include "GameTeam.h"
#include "Perception/AISightTargetInterface.h"
#include "CombatMode.h"

#include "ActorDamageComponent.h"
#include "CharacterPhysicalAnimComponent.h"
#include "WeaponEquipperInterface.h"

#include "BaseCharacter.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWeaponEquipSignature, AWeaponBase* const, Weapon);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWeaponHolsterSignature, AWeaponBase* const, Weapon);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnWeaponDropSignature, AWeaponBase* const, Weapon);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnAimState, bool, IsAiming);

class UInputAction;
struct FInputActionValue;
class AWeaponBase;
class AGrenade;

UCLASS(config = Game)
class PLAYERMODULE_API ABaseCharacter : public ACharacter, public IGenericTeamAgentInterface, public IAISightTargetInterface, public IWeaponEquipperInterface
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

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Physical Animation", meta = (AllowPrivateAccess = "true"))
	UCharacterPhysicalAnimComponent* PhysicalAnimComponent;

	//////////////////////////////////////////////////////////////////////////
	// State Data

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "State Data", meta = (AllowPrivateAccess = "true"))
	bool bIsAiming = false;

	//////////////////////////////////////////////////////////////////////////
	// Animation

	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	TSubclassOf<UAnimInstance> UnarmedAnimBlueprint;

	UPROPERTY(EditDefaultsOnly, Category = "Animation")
	UAnimMontage* GrenadeThrowMontage;

	//////////////////////////////////////////////////////////////////////////
	// Spawn Data

	UPROPERTY(EditDefaultsOnly, Category = "Spawn Data", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<AWeaponBase> WeaponBP;

	UPROPERTY(EditAnywhere, Category = "Spawn Data", meta = (AllowPrivateAccess = "true"))
	FDataTableRowHandle SpawnPrimaryWeapon;

	UPROPERTY(EditAnywhere, Category = "Spawn Data", meta = (AllowPrivateAccess = "true"))
	FDataTableRowHandle SpawnSecondaryWeapon;

	UPROPERTY(EditAnywhere, Category = "Spawn Data", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<AGrenade> GrenadeBP;

public:
	ABaseCharacter();

	//////////////////////////////////////////////////////////////////////////
	// IGenericTeamAgentInterface Impl

	virtual void		   SetGenericTeamId(const FGenericTeamId& NewTeamID) override;
	virtual FGenericTeamId GetGenericTeamId() const override { return uint8(TeamId); }

	//////////////////////////////////////////////////////////////////////////
	// IAISightTargetInterface Imp

	virtual UAISense_Sight::EVisibilityResult CanBeSeenFrom(const FCanBeSeenFromContext& Context, FVector& OutSeenLocation, int32& OutNumberOfLoSChecksPerformed, int32& OutNumberOfAsyncLosCheckRequested, float& OutSightStrength, int32* UserData = nullptr, const FOnPendingVisibilityQueryProcessedDelegate* Delegate = nullptr) override;

	//////////////////////////////////////////////////////////////////////////
	// IWeaponEquipperInterface Impl

	UFUNCTION(BlueprintCallable)
	virtual void PickUpWeapon(AWeaponBase* const Weapon) override;

	virtual bool HasWeaponEquipped(AWeaponBase*& OutWeapon, const AWeaponBase& Weapon) const override;

	//////////////////////////////////////////////////////////////////////////
	// UFUNCTIONS

	UFUNCTION(BlueprintCallable)
	void SwapWeapon();

	UFUNCTION(BlueprintCallable, BlueprintPure = false, meta = (ExpandBoolAsExecs = "ReturnValue"))
	bool TryGetWeaponInSocket(AWeaponBase*& OutWeapon, const FName SocketName) const;

	UFUNCTION(BlueprintCallable)
	void SetCombatMode(ECombatMode NewCombatMode);

	//////////////////////////////////////////////////////////////////////////
	// Getters

	UFUNCTION(BlueprintCallable)
	const bool IsInCombat() const;

	const bool IsAiming() const { return bIsAiming; }
	const bool IsShoulderSwapped() const { return bInvertShoulder; }
	const bool IsSprinting() const { return bIsSprinting; }
	const bool IsCrouching() const;

	const class USpringArmComponent*   GetCameraBoom() const { return CameraBoom; }
	const class UCameraComponent*	   GetFollowCamera() const { return FollowCamera; }
	const class UActorDamageComponent* GetDamageComponent() const { return DamageComponent; }

	FVector GetAimLocation() const;

	AWeaponBase* GetWeaponInSocket(const FName& SocketName) const;
	const FName& GetSocketNameForWeapon(const AWeaponBase& Weapon) const;

	USplineComponent* GetPathSpline() const;

	UAnimInstance* GetAnimInstance() const;

	virtual void GetActorEyesViewPoint(FVector& OutLocation, FRotator& OutRotation) const override;

	FVector GetGrenadeThrowFromLocation() const;

	//////////////////////////////////////////////////////////////////////////
	// Interactions

	void Aim(const bool bAim);
	void Sprint(const bool StartSprint);
	void SwapShoulder();

	UFUNCTION(BlueprintCallable, Category = "Interactions")
	bool Shoot(const FVector& Location);

	UFUNCTION(BlueprintCallable, Category = "Interactions")
	bool Reload();

	UFUNCTION(BlueprintCallable, Category = "Interactions")
	void EquipPrimary();

	UFUNCTION(BlueprintCallable, Category = "Interactions")
	void EquipSecondary();

	UFUNCTION(BlueprintCallable, Category = "Interactions")
	void ThrowGrenade(const FVector& Velocity);

	UFUNCTION(BlueprintCallable, Category = "Interactions")
	void SpawnGrenade(const bool bThrow = true);

	//////////////////////////////////////////////////////////////////////////
	// Events

	UPROPERTY(BlueprintAssignable)
	FOnWeaponEquipSignature OnWeaponEquip;

	UPROPERTY(BlueprintAssignable)
	FOnWeaponHolsterSignature OnWeaponHoster;

	UPROPERTY(BlueprintAssignable)
	FOnWeaponDropSignature OnWeaponDrop;

	UPROPERTY(BlueprintAssignable)
	FOnAimState OnAimStateChanged;

protected:
	virtual float InternalTakePointDamage(float Damage, FPointDamageEvent const& PointDamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

	// To add mapping context
	virtual void BeginPlay();

	virtual void Tick(float DeltaTime) override;

	void EquipWeapon(AWeaponBase& Weapon);
	void HolsterWeapon(AWeaponBase& Weapon) const;
	void DropWeapon(AWeaponBase& Weapon);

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

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	float CrouchWalkSpeed = 80.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	float CrouchRunSpeed = 160.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	float PeakHeight = 40.f;

	//////////////////////////////////////////////////////////////////////////
	// Camera

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Camera")
	float DefaultSpringArmLength = 180.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Camera")
	float AimingSpringArmLength = 100.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Camera")
	float RightShoulderOffset = 40.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Camera")
	float LeftShoulderOffset = -20.f;

	//////////////////////////////////////////////////////////////////////////
	// AI

	UPROPERTY(EditInstanceOnly, Category = AI)
	AActor* PathSplineActor;

	UPROPERTY(EditAnywhere, Category = AI)
	EGameTeam TeamId;

private:
	UFUNCTION()
	void OnCombatModeChanged(ECombatMode NewCombatMode);

	UFUNCTION()
	void OnHealthChanged();

	UFUNCTION()
	void OnTookPointDamage(AActor* DamagedActor, float Damage, AController* InstigatedBy, FVector HitLocation, UPrimitiveComponent* FHitComponent, FName BoneName, FVector ShotFromDirection, const UDamageType* DamageType, AActor* DamageCauser);

	float GetRunSpeed() const;
	float GetWalkSpeed() const;
	void  UpdateMovementSpeed();

	bool bIsSprinting = false;

	void OnDeath(AActor* const DeathSource);

	float DesiredSpringArmLength = 0.0f;
	float DesiredSpringArmYOffset = 0.0f;

	AWeaponBase* LastEquippedWeapon = nullptr;

	bool bInvertShoulder = false;
	bool bThrowingGrenade = false;

	FVector CachedGrenadeVelocity;

	float CachedCrouchedHalfHeight = 0.0f;

public:
	static const FName PrimaryWeaponSocket;
	static const FName SecondaryWeaponSocket;
	static const FName EquippedWeaponSocket;
};
