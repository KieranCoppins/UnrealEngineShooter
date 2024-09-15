#pragma once

#include "CoreMinimal.h"
#include "WeaponData.h"
#include "InteractableActor.h"

#include "WeaponBase.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnWeaponFireSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnWeaponReloadSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnWeaponAttached);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnWeaponDetached);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnAmmoChanged);

UCLASS()
class WEAPONSMODULE_API AWeaponBase : public AInteractableActor
{
	GENERATED_BODY()

	struct FAmmoData
	{
	public:
		FAmmoData() = delete;
		FAmmoData(AWeaponBase* const Owner)
			: _Value(0), Owner(Owner)
		{
			check(Owner);
		};

		void Value(const uint8 NewValue)
		{
			check(Owner);
			_Value = NewValue;
			Owner->OnAmmoChanged.Broadcast();
		};
		uint8 Value() const { return _Value; };

		FAmmoData& operator=(const uint8 NewValue);
		FAmmoData& operator+=(const uint8 NewValue);
		FAmmoData& operator-=(const uint8 NewValue);
		FAmmoData& operator++();
		FAmmoData& operator--();

		operator uint8() const { return _Value; };

	private:
		uint8			   _Value = 0;
		AWeaponBase* const Owner;
	};

public:
	AWeaponBase();

	/** Allows us to set weapon data in editor */
	virtual void OnConstruction(const FTransform& Transform) override;

	/** We must also set the data again here, it appears that weapon data gets reset somewhere? */
	virtual void PreInitializeComponents() override;

	virtual void BeginPlay() override;

	virtual void Tick(float DeltaTime) override;

	/** Allows us to manually load weapon data */
	void LoadWeaponData(FDataTableRowHandle NewWeaponData);
	void RefreshWeaponData();

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	virtual bool Fire(const FVector TargetLocation);

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	virtual void Reload(bool bAffectAmmo = true);

	UFUNCTION(BlueprintCallable, Category = "Components")
	USkeletalMeshComponent* GetMesh() const { return Mesh; }

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	FVector2D GetRecoilOffset() const { return RecoilOffset; }

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	uint8 GetCurrentAmmo() const { return CurrentAmmo; }

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	uint8 GetCurrentClip() const { return CurrentClip; }

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	const FWeaponData& GetWeaponData() const { return WeaponData; }

	FVector GetMuzzleLocation() const;

	bool GetTriggerPulled() const { return bTriggerPulled; }

	void SetTriggerPulled(const bool Value);

	int GetShotsFired() const { return ShotsFired; }

	//////////////////////////////////////////////////////////////////////////
	// InteractableActor Impl

	virtual void	Interact(AActor* const Interactor) override;
	virtual FVector GetInteractableLocation() const override;
	virtual bool	IsInteractable(AActor* const Interactor) const override;
	virtual FName	GetName(AActor* const Interactor) const override;

	bool HasWeaponEquipped(AWeaponBase*& OutWeapon, class ABaseCharacter* Character) const;

	//////////////////////////////////////////////////////////////////////////
	// Events

	UPROPERTY(BlueprintAssignable, Category = "Weapon")
	FOnWeaponFireSignature OnWeaponFire;

	UPROPERTY(BlueprintAssignable, Category = "Weapon")
	FOnWeaponReloadSignature OnWeaponReload;

	UPROPERTY(BlueprintAssignable, Category = "Weapon")
	FOnWeaponAttached OnWeaponAttached;

	UPROPERTY(BlueprintAssignable, Category = "Weapon")
	FOnWeaponDetached OnWeaponDetached;

	UPROPERTY(BlueprintAssignable, Category = "Weapon")
	FOnAmmoChanged OnAmmoChanged;

protected:
	FVector2D RecoilOffset = FVector2D::ZeroVector;

private:
	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	FWeaponData WeaponData;

	UPROPERTY(EditAnywhere, Category = "Weapon")
	FDataTableRowHandle WeaponDataHandle;

	UPROPERTY(EditDefaultsOnly, Category = "Components")
	class USkeletalMeshComponent* Mesh;

	bool  bTriggerPulled = false;
	int	  ShotsFired = 0;
	float FireCooldown = 0.0f;

	FAmmoData CurrentAmmo = FAmmoData(this);
	FAmmoData CurrentClip = FAmmoData(this);

public:
	static const FName MuzzleSocket;
	static const FName LeftHandSocket;

	friend struct FAmmoData;
};