// SpaceStationCoop

#include "Hazards/SSStationEvent.h"
#include "Hazards/SSEventManagerComponent.h"
#include "Core/SSGameState.h"

void USSStationEvent::Start(USSEventManagerComponent* InManager)
{
	Manager = InManager;
	OnStarted();
}

void USSStationEvent::End()
{
	OnEnded();
}

void USSStationEvent::OnStarted_Implementation()
{
}

void USSStationEvent::OnEnded_Implementation()
{
}

UWorld* USSStationEvent::GetWorld() const
{
	if (HasAnyFlags(RF_ClassDefaultObject) || Manager == nullptr)
	{
		return nullptr;
	}
	return Manager->GetWorld();
}

ASSGameState* USSStationEvent::GetGameState() const
{
	return Manager != nullptr ? Cast<ASSGameState>(Manager->GetOwner()) : nullptr;
}
