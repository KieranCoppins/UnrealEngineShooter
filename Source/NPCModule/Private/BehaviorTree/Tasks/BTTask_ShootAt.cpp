// Fill out your copyright notice in the Description page of Project Settings.

#include "BehaviorTree/Tasks/BTTask_ShootAt.h"
#include "BaseNpcController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Vector.h"
#include "BehaviorTree/Blackboard/BlackboardKeyType_Object.h"
#include "AISystem.h"

UBTTask_ShootAt::UBTTask_ShootAt()
{
	NodeName = TEXT("Shoot At");
	INIT_TASK_NODE_NOTIFY_FLAGS();

	BlackboardKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_ShootAt, BlackboardKey), AActor::StaticClass());
	BlackboardKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_ShootAt, BlackboardKey));
}

EBTNodeResult::Type UBTTask_ShootAt::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	FBTTask_ShootAtMemory*		Memory = CastInstanceNodeMemory<FBTTask_ShootAtMemory>(NodeMemory);
	UBlackboardComponent* const BlackboardComponent = OwnerComp.GetBlackboardComponent();

	if (ensureAlways(Memory))
	{
		Memory->NpcController = Cast<ABaseNpcController>(OwnerComp.GetAIOwner());
		Memory->EquippedWeapon = Cast<AWeaponBase>(OwnerComp.GetBlackboardComponent()->GetValueAsObject(EquippedWeaponKey.SelectedKeyName));
		if (!GetTargetLocation(OwnerComp, Memory->TargetLocation) || !Memory->NpcController || !Memory->EquippedWeapon)
		{
			return EBTNodeResult::Failed;
		}
		// Setup observers
		if (bObserveBlackboardValue && ensureAlways(BlackboardComponent))
		{
			RegisterObserver(Memory->EquippedWeaponObserverHandle, *BlackboardComponent, BlackboardKey.GetSelectedKeyID(), FOnBlackboardChangeNotification::CreateUObject(this, &UBTTask_ShootAt::OnEquippedWeaponChanged));
		}
	}

	return EBTNodeResult::InProgress;
}

FString UBTTask_ShootAt::GetStaticDescription() const
{
	return FString::Printf(TEXT("Shoot %d times at %s"), ShotsToFire, *BlackboardKey.SelectedKeyName.ToString());
}

void UBTTask_ShootAt::InitializeMemory(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTMemoryInit::Type InitType) const
{
	FBTTask_ShootAtMemory* Memory = InitializeNodeMemory<FBTTask_ShootAtMemory>(NodeMemory, InitType);
}

void UBTTask_ShootAt::CleanupMemory(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTMemoryClear::Type CleanupMode) const
{
	CleanupNodeMemory<FBTTask_ShootAtMemory>(NodeMemory, CleanupMode);
}

void UBTTask_ShootAt::OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult)
{
	FBTTask_ShootAtMemory* Memory = CastInstanceNodeMemory<FBTTask_ShootAtMemory>(NodeMemory);
	if (ensureAlways(Memory))
	{
		Memory->ShotsFired = 0;

		UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();
		if (ensure(BlackboardComp))
		{
			if (Memory->EquippedWeaponObserverHandle.IsValid())
			{
				BlackboardComp->UnregisterObserver(BlackboardKey.GetSelectedKeyID(), Memory->EquippedWeaponObserverHandle);
			}
			Memory->EquippedWeaponObserverHandle.Reset();
		}
	}
}

EBlackboardNotificationResult UBTTask_ShootAt::OnEquippedWeaponChanged(const UBlackboardComponent& Blackboard, FBlackboard::FKey ChangedKeyID)
{
	UBehaviorTreeComponent* BehaviorComp = Cast<UBehaviorTreeComponent>(Blackboard.GetBrainComponent());
	if (BehaviorComp == nullptr)
	{
		return EBlackboardNotificationResult::RemoveObserver;
	}

	uint8*					  RawMemory = BehaviorComp->GetNodeMemory(this, BehaviorComp->FindInstanceContainingNode(this));
	FBTTask_ShootAtMemory*	  Memory = CastInstanceNodeMemory<FBTTask_ShootAtMemory>(RawMemory);
	const EBTTaskStatus::Type TaskStatus = BehaviorComp->GetTaskStatus(this);

	if (TaskStatus != EBTTaskStatus::Active)
	{
		Memory->EquippedWeaponObserverHandle.Reset();
		return EBlackboardNotificationResult::RemoveObserver;
	}

	if (Memory)
	{
		Memory->EquippedWeapon = Cast<AWeaponBase>(Blackboard.GetValueAsObject(EquippedWeaponKey.SelectedKeyName));
	}

	return EBlackboardNotificationResult::ContinueObserving;
}

void UBTTask_ShootAt::TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	FBTTask_ShootAtMemory* Memory = CastInstanceNodeMemory<FBTTask_ShootAtMemory>(NodeMemory);
	if (Memory)
	{
		GetTargetLocation(OwnerComp, Memory->TargetLocation);
		EBTNodeResult::Type NodeResult = ShootAtTarget(OwnerComp, NodeMemory);
		if (NodeResult != EBTNodeResult::InProgress)
		{
			FinishLatentTask(OwnerComp, NodeResult);
		}
	}
	else
	{
		FinishLatentTask(OwnerComp, EBTNodeResult::Failed);
	}
}

EBTNodeResult::Type UBTTask_ShootAt::ShootAtTarget(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	FBTTask_ShootAtMemory*		Memory = CastInstanceNodeMemory<FBTTask_ShootAtMemory>(NodeMemory);
	UBlackboardComponent* const BlackboardComponent = OwnerComp.GetBlackboardComponent();

	if (ensureAlways(Memory) && ensureAlways(Memory->NpcController) && ensureAlways(BlackboardComponent))
	{
		if (Memory->NpcController->ShootAt(Memory->TargetLocation))
		{
			Memory->ShotsFired++;

			if (Memory->ShotsFired < ShotsToFire)
			{
				return EBTNodeResult::InProgress;
			}
			else
			{
				return EBTNodeResult::Succeeded;
			}
		}
		else
		{
			// Failed to shoot, check our ammo
			if (Memory->EquippedWeapon)
			{
				if (Memory->EquippedWeapon->GetCurrentClip() == 0)
				{
					// Out of ammo, succeed the task
					return EBTNodeResult::Succeeded;
				}
				else
				{
					// We can't shoot yet, wait for the next frame
					return EBTNodeResult::InProgress;
				}
			}
			else
			{
				// We have no weapon, fail the task
				return EBTNodeResult::Failed;
			}
		}
	}
	return EBTNodeResult::Failed;
}

bool UBTTask_ShootAt::GetTargetLocation(UBehaviorTreeComponent& OwnerComp, FVector& OutLocation) const
{
	UBlackboardComponent* const BlackboardComponent = OwnerComp.GetBlackboardComponent();
	if (ensureAlways(BlackboardComponent))
	{
		if (BlackboardKey.SelectedKeyType == UBlackboardKeyType_Vector::StaticClass())
		{
			OutLocation = BlackboardComponent->GetValueAsVector(BlackboardKey.SelectedKeyName);
			return true;
		}
		else if (BlackboardKey.SelectedKeyType == UBlackboardKeyType_Object::StaticClass())
		{
			if (AActor* const LocationActor = Cast<AActor>(BlackboardComponent->GetValueAsObject(BlackboardKey.SelectedKeyName)))
			{
				OutLocation = LocationActor->GetActorLocation();
				if (ACharacter* const Character = Cast<ACharacter>(LocationActor))
				{
					// We should target center mass of the character skeleton, on metahumans this is spine_05 bone
					check(Character->GetMesh());
					OutLocation = Character->GetMesh()->GetBoneLocation(TEXT("spine_05"));
				}
				return true;
			}
		}
	}
	return false;
}

void UBTTask_ShootAt::RegisterObserver(FDelegateHandle& Handle, UBlackboardComponent& BlackboardComponent, FBlackboard::FKey Key, FOnBlackboardChangeNotification Delegate)
{
	if (Handle.IsValid())
	{
		BlackboardComponent.UnregisterObserver(Key, Handle);
	}
	Handle = BlackboardComponent.RegisterObserver(Key, this, Delegate);
}