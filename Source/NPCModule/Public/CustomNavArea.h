// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NavAreas/NavArea.h"
#include "CrouchState.h"
#include "CustomNavArea.generated.h"

/**
 *
 */
UCLASS()
class NPCMODULE_API UCustomNavArea : public UNavArea
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	ECrouchState CrouchState = ECrouchState::None;
};
