// SpaceStationCoop

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Templates/SubclassOf.h"
#include "SSEventManagerComponent.generated.h"

class USSStationEvent;

/** Replicated event announcement; Sequence forces delivery of repeats. */
USTRUCT()
struct FSSEventAnnouncement
{
	GENERATED_BODY()

	UPROPERTY()
	FText Text;

	UPROPERTY()
	int32 Sequence = 0;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnStationEventAnnounced, FText, EventText);

/**
 * "It Gets Worse" — fires weighted-random station events at random intervals.
 * Lives on ASSGameState (created in its constructor, no level setup needed).
 *
 * Server-only simulation on one-shot timers: after an initial grace period,
 * waits a random MinEventInterval..MaxEventInterval, fires one event picked
 * by weight, reschedules. Timed events (Duration > 0) get an end timer.
 * Clients only receive the replicated announcement (OnEventAnnounced —
 * bind the HUD to it; chaos that's invisible isn't funny).
 *
 * Everything is tunable in the editor; new events are added by putting a
 * USSStationEvent subclass into EventClasses, never by editing this manager.
 */
UCLASS(ClassGroup = (SS), meta = (BlueprintSpawnableComponent))
class SPACE_API USSEventManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	USSEventManagerComponent();

	/** Master switch — turn off for calm playtests. */
	UPROPERTY(EditAnywhere, Category = "Events")
	bool bEventsEnabled = true;

	/** Calm seconds at shift start before the first event can fire. */
	UPROPERTY(EditAnywhere, Category = "Events")
	float InitialGracePeriod = 60.f;

	/** Shortest wait between events (seconds). */
	UPROPERTY(EditAnywhere, Category = "Events")
	float MinEventInterval = 45.f;

	/** Longest wait between events (seconds). */
	UPROPERTY(EditAnywhere, Category = "Events")
	float MaxEventInterval = 120.f;

	/** The pool of possible chaos, picked by each class's Weight. */
	UPROPERTY(EditAnywhere, Category = "Events")
	TArray<TSubclassOf<USSStationEvent>> EventClasses;

	/** Fired on server and all clients whenever an event starts or ends. */
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnStationEventAnnounced OnEventAnnounced;

	/** Server-side. Fire a specific event immediately (testing / scripted beats). */
	UFUNCTION(BlueprintCallable, Category = "Events")
	void TriggerEventNow(TSubclassOf<USSStationEvent> EventClass);

protected:
	virtual void BeginPlay() override;

	void ScheduleNextEvent();
	void FireRandomEvent();
	void StartEvent(TSubclassOf<USSStationEvent> EventClass);
	void EndEvent(USSStationEvent* Event);
	void Announce(const FText& Text);

	UPROPERTY(ReplicatedUsing = OnRep_Announcement)
	FSSEventAnnouncement Announcement;

	UFUNCTION()
	void OnRep_Announcement();

	/** Server-only; keeps running timed events alive for the GC. */
	UPROPERTY()
	TArray<TObjectPtr<USSStationEvent>> ActiveEvents;

	FTimerHandle NextEventTimer;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
