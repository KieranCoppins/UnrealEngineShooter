#pragma once

#include "CoreMinimal.h"
#include "GenericTeamAgentInterface.h"
#include "GameTeam.generated.h"

UENUM(BlueprintType)
enum class EGameTeam : uint8
{
	Player,
	Enemy
};

USTRUCT(BlueprintType)
struct FTeamAttitude
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<TEnumAsByte<ETeamAttitude::Type>> Attitude;

	FTeamAttitude(){};

	FTeamAttitude(std::initializer_list<TEnumAsByte<ETeamAttitude::Type>> Attitudes)
		: Attitude(std::move(Attitudes)){};
};