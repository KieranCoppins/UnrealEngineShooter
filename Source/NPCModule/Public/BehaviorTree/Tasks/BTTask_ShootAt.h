// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AITypes.h"
#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_ShootAt.generated.h"

struct FBTTask_ShootAtMemory
{
	uint8					  ShotsFired = 0;
	class ABaseNpcController* NpcController = nullptr;
	class AWeaponBase*		  EquippedWeapon = nullptr;
	FVector					  TargetLocation;
	FDelegateHandle			  EquippedWeaponObserverHandle;
};

/**
 * Shoots multiple times at a target location.
 */
UCLASS()
class NPCMODULE_API UBTTask_ShootAt : public UBTTask_BlackboardBase // Inherit from UBTTask_BlackboardBase since it initializes the BlackboardKey. Thank you Epic, very cool!
{
	GENERATED_BODY()

	UBTTask_ShootAt();

public:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

	virtual uint16 GetInstanceMemorySize() const override { return sizeof(FBTTask_ShootAtMemory); }
	virtual void   InitializeMemory(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTMemoryInit::Type InitType) const override;
	virtual void   CleanupMemory(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTMemoryClear::Type CleanupMode) const override;
	virtual void   OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult) override;

	EBlackboardNotificationResult OnEquippedWeaponChanged(const UBlackboardComponent& Blackboard, FBlackboard::FKey ChangedKeyID);

	virtual FString GetStaticDescription() const override;

protected:
	virtual void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

	EBTNodeResult::Type ShootAtTarget(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory);
	bool				GetTargetLocation(UBehaviorTreeComponent& OwnerComp, FVector& OutLocation) const;

	UPROPERTY(EditAnywhere)
	uint8 ShotsToFire = 5;

	UPROPERTY(EditAnywhere, Category = Blackboard)
	FBlackboardKeySelector EquippedWeaponKey;

	UPROPERTY(EditAnywhere, Category = Blackboard)
	bool bObserveBlackboardValue = true;

private:
	void RegisterObserver(FDelegateHandle& Handle, UBlackboardComponent& BlackboardComponent, FBlackboard::FKey Key, FOnBlackboardChangeNotification Delegate);
};
