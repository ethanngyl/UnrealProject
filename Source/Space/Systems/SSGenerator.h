// SpaceStationCoop

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interaction/SSInteractable.h"
#include "SSGenerator.generated.h"

class USSStationSystemComponent;
class UStaticMeshComponent;

/**
 * The station's power plant. While operational it feeds the shared power pool
 * on the GameState and steadily wears out; once broken the station starts
 * dying. Pressing E repairs it a chunk at a time — the M1 loop.
 *
 * Blueprint subclass assigns the grey-box mesh and tunes the numbers.
 */
UCLASS()
class SPACE_API ASSGenerator : public AActor, public ISSInteractable
{
	GENERATED_BODY()

public:
	ASSGenerator();

	//~ ISSInteractable — server-side: one repair chunk per press
	virtual void Interact_Implementation(ASSCharacter* Interactor) override;

	USSStationSystemComponent* GetSystem() const { return System; }

	/** Power fed into the shared pool per second while operational. */
	UPROPERTY(EditAnywhere, Category = "Generator")
	float PowerPerSecond = 4.f;

	/** Health restored per E press. */
	UPROPERTY(EditAnywhere, Category = "Generator")
	float RepairPerInteract = 20.f;

	/** Seconds between generation steps. */
	UPROPERTY(EditAnywhere, Category = "Generator")
	float GenerationTickInterval = 1.f;

protected:
	virtual void BeginPlay() override;

	/** Server timer callback. */
	void TickGeneration();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Generator")
	TObjectPtr<UStaticMeshComponent> Mesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Generator")
	TObjectPtr<USSStationSystemComponent> System;

	FTimerHandle GenerationTimer;
};
