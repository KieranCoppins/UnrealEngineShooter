#pragma once

#include "CoreMinimal.h"
#include "NpcRole.generated.h"

UENUM(BlueprintType, meta = (Bitflags))
enum class ENpcRole : uint8
{
	None = 0,
	Shooter = 1 << 1,
	Flanker = 1 << 2,
	Pusher = 1 << 3,
	Grenadier = 1 << 4,
	Aimer = 1 << 5,
};