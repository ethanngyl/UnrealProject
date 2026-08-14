// SpaceStationCoop

#include "Core/SSGameMode.h"
#include "Core/SSGameState.h"

ASSGameMode::ASSGameMode()
	: Super()
{
	GameStateClass = ASSGameState::StaticClass();
}
