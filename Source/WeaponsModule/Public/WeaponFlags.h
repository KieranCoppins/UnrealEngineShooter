#pragma once

#include "CoreMinimal.h"
#include "WeaponFlags.generated.h"

UENUM(BlueprintType, meta = (Bitflags, UseEnumValuesAsMaskValuesInEditor = "true"))
enum class EWeaponFlags : uint8
{
    NONE        = 0 UMETA(Hidden),
    AUTOMATIC   = 0x01,
    BURST       = 0x02,
    SINGLE      = 0x04,
};
ENUM_CLASS_FLAGS(EWeaponFlags);