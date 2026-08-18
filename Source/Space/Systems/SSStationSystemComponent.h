// SpaceStationCoop

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SSStationSystemComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnSystemHealthChanged, float, Health, float, MaxHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSystemOperationalChanged, bool, bOperational);

/**
 * Shared "this machine slowly falls apart" behavior for station machinery
 * (generator, life support, future systems). Health decays on a server timer
 * (no per-frame Tick); at zero the system goes offline and stays offline
 * until repaired past RestartHealthThreshold — so a broken machine needs
 * real attention, not one tap.
 *
 * Server-authoritative: Repair() only acts on the server. Clients get state
 * through OnReps, which feed the BlueprintAssignable delegates for UI/FX.
 */
UCLASS(ClassGroup = (SS), meta = (BlueprintSpawnableComponent))
class SPACE_API USSStationSystemComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	USSStationSystemComponent();

	UPROPERTY(EditAnywhere, Category = "Station System")
	float MaxHealth = 100.f;

	/** Wear per second while running. */
	UPROPERTY(EditAnywhere, Category = "Station System")
	float DegradePerSecond = 2.f;

	/** A broken system restarts only once repaired to at least this health. */
	UPROPERTY(EditAnywhere, Category = "Station System")
	float RestartHealthThreshold = 30.f;

	/** Seconds between degradation steps. */
	UPROPERTY(EditAnywhere, Category = "Station System")
	float DegradeTickInterval = 1.f;

	UPROPERTY(BlueprintAssignable, Category = "Station System")
	FOnSystemHealthChanged OnHealthChanged;

	UPROPERTY(BlueprintAssignable, Category = "Station System")
	FOnSystemOperationalChanged OnOperationalChanged;

	UFUNCTION(BlueprintPure, Category = "Station System")
	bool IsOperational() const { return bOperational; }

	UFUNCTION(BlueprintPure, Category = "Station System")
	float GetHealth() const { return Health; }

	/** Server-side. Restore health; may bring a broken system back online. */
	void Repair(float Amount);

	/** Server-side. Wear or hazard damage; at zero health the system breaks. */
	void ApplyDamage(float Amount);

protected:
	virtual void BeginPlay() override;

	/** Server timer callback. */
	void TickDegrade();

	void SetOperational(bool bNewOperational);

	UPROPERTY(ReplicatedUsing = OnRep_Health)
	float Health = 0.f;

	UPROPERTY(ReplicatedUsing = OnRep_Operational)
	bool bOperational = true;

	UFUNCTION()
	void OnRep_Health();

	UFUNCTION()
	void OnRep_Operational();

	FTimerHandle DegradeTimer;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
