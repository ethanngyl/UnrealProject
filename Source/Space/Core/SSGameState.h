// SpaceStationCoop

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "SSGameState.generated.h"

class USSEventManagerComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnResourceChanged, float, NewValue, float, MaxValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStationLost);

/**
 * The one shared station. One power budget, one oxygen pool — your mistake is
 * everyone's problem.
 *
 * Server simulates on a timer (no Tick): the station constantly draws power;
 * generators feed it back via AddPower. While powered, life support
 * regenerates oxygen faster than the crew breathes it; unpowered, oxygen only
 * drains — and drains faster with more crew aboard. Oxygen at zero loses the
 * shift (OnStationLost).
 *
 * Clients receive Power/Oxygen through OnReps that feed the HUD delegates.
 */
UCLASS()
class SPACE_API ASSGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	ASSGameState();

	UPROPERTY(EditDefaultsOnly, Category = "Resources")
	float MaxPower = 100.f;

	UPROPERTY(EditDefaultsOnly, Category = "Resources")
	float MaxOxygen = 100.f;

	/** The station's constant power draw (lights, gravity, questionable vending machine). */
	UPROPERTY(EditDefaultsOnly, Category = "Resources")
	float BasePowerDrainPerSecond = 2.f;

	/** Oxygen breathed per crew member per second. */
	UPROPERTY(EditDefaultsOnly, Category = "Resources")
	float OxygenDrainPerCrewPerSecond = 0.5f;

	/** Oxygen restored per second by life support while the station has power. */
	UPROPERTY(EditDefaultsOnly, Category = "Resources")
	float OxygenRegenPerSecond = 3.f;

	/** Seconds between resource simulation steps. */
	UPROPERTY(EditDefaultsOnly, Category = "Resources")
	float ResourceTickInterval = 1.f;

	UPROPERTY(BlueprintAssignable, Category = "Resources")
	FOnResourceChanged OnPowerChanged;

	UPROPERTY(BlueprintAssignable, Category = "Resources")
	FOnResourceChanged OnOxygenChanged;

	/** The station is lost — shift over. Fired on server and all clients. */
	UPROPERTY(BlueprintAssignable, Category = "Resources")
	FOnStationLost OnStationLost;

	/** Server-side. Generators (and future sources) feed the shared pool. */
	void AddPower(float Amount);

	/** Server-side. Hazards/events knock power out of the shared pool. */
	void DrainPower(float Amount);

	/** Server-side. Hazards/events vent oxygen directly. */
	void DrainOxygen(float Amount);

	/** Server-side. Timed hazards register extra oxygen loss per second… */
	void AddExtraOxygenDrain(float PerSecond);

	/** …and unregister it when they end. */
	void RemoveExtraOxygenDrain(float PerSecond);

	USSEventManagerComponent* GetEventManager() const { return EventManager; }

	UFUNCTION(BlueprintPure, Category = "Resources")
	float GetPower() const { return Power; }

	UFUNCTION(BlueprintPure, Category = "Resources")
	float GetOxygen() const { return Oxygen; }

	UFUNCTION(BlueprintPure, Category = "Resources")
	bool HasPower() const { return Power > KINDA_SMALL_NUMBER; }

	UFUNCTION(BlueprintPure, Category = "Resources")
	bool IsStationLost() const { return bStationLost; }

protected:
	virtual void BeginPlay() override;

	/** Server timer callback. */
	void TickResources();

	UPROPERTY(ReplicatedUsing = OnRep_Power)
	float Power = 0.f;

	UPROPERTY(ReplicatedUsing = OnRep_Oxygen)
	float Oxygen = 0.f;

	UPROPERTY(ReplicatedUsing = OnRep_StationLost)
	bool bStationLost = false;

	/** Sum of active leak effects; server-only, applied in TickResources. */
	float ExtraOxygenDrainPerSecond = 0.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Events", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USSEventManagerComponent> EventManager;

	UFUNCTION()
	void OnRep_Power();

	UFUNCTION()
	void OnRep_Oxygen();

	UFUNCTION()
	void OnRep_StationLost();

	FTimerHandle ResourceTimer;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
