#pragma once

#include "CoreMinimal.h"
#include "AnimCardinalDirection.generated.h"

UENUM(BlueprintType)
enum class EAnimCardinalDirection : uint8
{
    Forward,
    Backward,
    Left,
    Right,
};