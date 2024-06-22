#pragma once

#include "CoreMinimal.h"
#include "WeaponData.h"
#include "WeaponBase.generated.h"

UCLASS()
class WEAPONSMODULE_API AWeaponBase : public AActor
{
	GENERATED_BODY()

public:
	AWeaponBase();

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	virtual void Fire() { };

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	virtual void Reload() { };

	UFUNCTION(BlueprintCallable, Category = "Components")
	USkeletalMeshComponent* GetMesh() { return Mesh; }

	UPROPERTY(BlueprintReadOnly, Category = "Weapon")
	FWeaponData WeaponData;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	FName WeaponName;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	class UDataTable* WeaponDataTable;

protected:
	uint8 CurrentAmmo = 0;

private:
	UPROPERTY(EditDefaultsOnly, Category = "Components")
	class USkeletalMeshComponent* Mesh;
};