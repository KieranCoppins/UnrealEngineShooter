#pragma once

#include "CoreMinimal.h"
#include "CombatMode.generated.h"

UENUM(BlueprintType)
enum class ECombatMode : uint8
{
	Normal,
	Hidden,
	Combat
};