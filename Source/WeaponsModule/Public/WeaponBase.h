#pragma once

#include "CoreMinimal.h"
#include "WeaponData.h"
#include "WeaponBase.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnWeaponFireSignature);

UCLASS()
class WEAPONSMODULE_API AWeaponBase : public AActor
{
	GENERATED_BODY()

public:
	AWeaponBase();

	virtual void BeginPlay() override;

	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	virtual void Fire(const FVector TargetLocation);

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	virtual void Reload() { };

	UFUNCTION(BlueprintCallable, Category = "Components")
	USkeletalMeshComponent* GetMesh() const { return Mesh; }

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	FVector2D GetRecoilOffset() const { return RecoilOffset; }

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	uint8 GetCurrentAmmo() const { return CurrentAmmo; }

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	uint8 GetCurrentClip() const { return CurrentClip; }

	UPROPERTY(BlueprintReadOnly, Category = "Weapon")
	FWeaponData WeaponData;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	FName WeaponName;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	class UDataTable* WeaponDataTable;

	FVector GetMuzzleLocation() const;

	UPROPERTY(BlueprintAssignable, Category = "Weapon")
	FOnWeaponFireSignature OnWeaponFire;

protected:
	uint8 CurrentAmmo = 0;
	uint8 CurrentClip = 0;

	FVector2D RecoilOffset = FVector2D::ZeroVector;

private:
	UPROPERTY(EditDefaultsOnly, Category = "Components")
	class USkeletalMeshComponent* Mesh;

public:
	static const FName MuzzleSocket;
};