#pragma once

#include "CoreMinimal.h"
#include "CrouchState.generated.h"

UENUM(BlueprintType)
enum class ECrouchState : uint8
{
	None,
	Crouching,
	Standing
};