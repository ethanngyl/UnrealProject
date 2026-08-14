// SpaceStationCoop

#pragma once

#include "CoreMinimal.h"
#include "SpaceGameMode.h"
#include "SSGameMode.generated.h"

/**
 * SpaceStationCoop game mode. Inherits the template's pawn wiring
 * (BP_FirstPersonCharacter — reparent it to ASSCharacter, see README) and
 * installs the shared-resource GameState.
 */
UCLASS(minimalapi)
class ASSGameMode : public ASpaceGameMode
{
	GENERATED_BODY()

public:
	ASSGameMode();
};
