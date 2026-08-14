// SpaceStationCoop

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "SSInteractable.generated.h"

class ASSCharacter;

UINTERFACE(MinimalAPI, Blueprintable)
class USSInteractable : public UInterface
{
	GENERATED_BODY()
};

/**
 * Anything a crew member can press E on: items, repair panels, machines.
 * Interact is only ever executed on the server (golden path: client trace ->
 * Server RPC -> server validates -> Execute_Interact). Cosmetic reactions
 * belong in OnRep hooks on the implementing actor, not in here.
 */
class ISSInteractable
{
	GENERATED_BODY()

public:
	/** Server-side. Perform the interaction on behalf of Interactor. */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Interaction")
	void Interact(ASSCharacter* Interactor);
};
