#pragma once

#include "CoreMinimal.h"
#include "LocomotionState.generated.h"

UENUM(BlueprintType)
enum class ELocomotionState : uint8
{
    Idle,
    Walk,
    Jog,
    Sprint,
};