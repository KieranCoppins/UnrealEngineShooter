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

	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	virtual void Fire(const FVector TargetLocation);

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	virtual void Reload() { };

	UFUNCTION(BlueprintCallable, Category = "Components")
	USkeletalMeshComponent* GetMesh() const { return Mesh; }

	UPROPERTY(BlueprintReadOnly, Category = "Weapon")
	FWeaponData WeaponData;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	FName WeaponName;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	class UDataTable* WeaponDataTable;

	FVector GetMuzzleLocation() const;

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	FVector2D GetRecoilOffset() const { return RecoilOffset; }

protected:
	uint8 CurrentAmmo = 0;

	FVector2D RecoilOffset = FVector2D::ZeroVector;

private:
	UPROPERTY(EditDefaultsOnly, Category = "Components")
	class USkeletalMeshComponent* Mesh;

public:
	static const FName MuzzleSocket;
};