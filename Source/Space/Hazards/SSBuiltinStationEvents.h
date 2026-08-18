// SpaceStationCoop

#pragma once

#include "CoreMinimal.h"
#include "Hazards/SSStationEvent.h"
#include "SSBuiltinStationEvents.generated.h"

/** One-shot: a chunk of the shared power budget vanishes. */
UCLASS()
class SPACE_API USSEvent_PowerSurge : public USSStationEvent
{
	GENERATED_BODY()

public:
	USSEvent_PowerSurge();

	/** Power removed from the shared pool. */
	UPROPERTY(EditDefaultsOnly, Category = "Event")
	float PowerDrained = 30.f;

	virtual void OnStarted_Implementation() override;
};

/** Timed: extra oxygen drain until the leak seals itself. */
UCLASS()
class SPACE_API USSEvent_OxygenLeak : public USSStationEvent
{
	GENERATED_BODY()

public:
	USSEvent_OxygenLeak();

	/** Additional oxygen lost per second while the leak is open. */
	UPROPERTY(EditDefaultsOnly, Category = "Event")
	float ExtraOxygenDrainPerSecond = 2.f;

	virtual void OnStarted_Implementation() override;
	virtual void OnEnded_Implementation() override;
};

/** One-shot: a random generator takes a beating. */
UCLASS()
class SPACE_API USSEvent_GeneratorMalfunction : public USSStationEvent
{
	GENERATED_BODY()

public:
	USSEvent_GeneratorMalfunction();

	/** Health knocked off the unlucky generator. */
	UPROPERTY(EditDefaultsOnly, Category = "Event")
	float Damage = 40.f;

	virtual void OnStarted_Implementation() override;
};
