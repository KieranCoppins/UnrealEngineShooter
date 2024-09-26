// Fill out your copyright notice in the Description page of Project Settings.

#include "EnvQueryGenerator_NavZone.h"
#include "BaseNpcController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "NavZone.h"
#include "NpcManager.h"

void UEnvQueryGenerator_NavZone::GenerateItems(FEnvQueryInstance& QueryInstance) const
{
	UObject* BindOwner = QueryInstance.Owner.Get();
	SpaceBetween.BindData(BindOwner, QueryInstance.QueryID);

	float Density = SpaceBetween.GetValue();

	TArray<FNavLocation> GridPoints;

	if (AActor* const OwningActor = Cast<AActor>(QueryInstance.Owner))
	{
		if (ABaseNpcController* const OwningController = Cast<ABaseNpcController>(OwningActor->GetInstigatorController()))
		{
			if (ANpcManager* NpcManager = ANpcManager::GetInstance())
			{
				if (ANavZone* const AssignedNavZone = NpcManager->GetNpcAssignedZone(*OwningController))
				{
					FVector Center, Extents;
					AssignedNavZone->GetBounds().GetBox().GetCenterAndExtents(Center, Extents);

					int XCount = FMath::FloorToInt(Extents.X * 2 / Density);
					int YCount = FMath::FloorToInt(Extents.Y * 2 / Density);

					for (int X = 0; X < XCount; ++X)
					{
						for (int Y = 0; Y < YCount; ++Y)
						{
							FVector		 Location = Center + FVector(Density * (X - XCount / 2), Density * (Y - YCount / 2), 0);
							FNavLocation NavLocation;
							NavLocation.Location = Location;
							GridPoints.Add(NavLocation);
						}
					}
				}
			}
		}
	}

	ProjectAndFilterNavPoints(GridPoints, QueryInstance);
	StoreNavPoints(GridPoints, QueryInstance);
}
