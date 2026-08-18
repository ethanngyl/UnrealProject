// SpaceStationCoop

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SSStationEvent.generated.h"

class ASSGameState;
class USSEventManagerComponent;

/**
 * One unit of chaos. Subclass (C++ or Blueprint), set DisplayName / Weight /
 * Duration and implement OnStarted (and OnEnded for timed events); then add
 * the class to the event manager's list. Adding an event never requires
 * touching the manager.
 *
 * Instances only ever exist on the server; effects must go through
 * server-authoritative state (GameState pools, station system components)
 * which already replicates. Clients hear about the event through the
 * manager's replicated announcement.
 */
UCLASS(Blueprintable, Abstract)
class SPACE_API USSStationEvent : public UObject
{
	GENERATED_BODY()

public:
	/** Announced to the whole crew when the event fires. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Event")
	FText DisplayName;

	/** Relative pick probability among the manager's event list. */
	UPROPERTY(EditDefaultsOnly, Category = "Event")
	float Weight = 1.f;

	/** Seconds the event stays active; 0 = one-shot (OnEnded never called). */
	UPROPERTY(EditDefaultsOnly, Category = "Event")
	float Duration = 0.f;

	/** Server-side. Called by the manager. */
	void Start(USSEventManagerComponent* InManager);
	void End();

	/** Apply the event's effect. Server-side. */
	UFUNCTION(BlueprintNativeEvent, Category = "Event")
	void OnStarted();

	/** Undo/settle any timed effect. Server-side, only for Duration > 0. */
	UFUNCTION(BlueprintNativeEvent, Category = "Event")
	void OnEnded();

	virtual void OnStarted_Implementation();
	virtual void OnEnded_Implementation();

	/** World access so Blueprint subclasses and actor iterators work. */
	virtual UWorld* GetWorld() const override;

	UFUNCTION(BlueprintPure, Category = "Event")
	ASSGameState* GetGameState() const;

protected:
	UPROPERTY()
	TObjectPtr<USSEventManagerComponent> Manager;
};
