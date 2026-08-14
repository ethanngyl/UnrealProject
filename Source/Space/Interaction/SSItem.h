// SpaceStationCoop

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interaction/SSInteractable.h"
#include "SSItem.generated.h"

class ASSCharacter;
class UStaticMeshComponent;

/**
 * A physical prop the crew can pick up (E), carry in the 3-slot inventory and
 * drop (Q). Server-authoritative: pickup/drop only ever happen on the server;
 * clients learn about it through OnRep_HoldingCharacter.
 *
 * Blueprint subclasses assign the mesh and DisplayName (content lives in BP,
 * simulation lives here).
 */
UCLASS()
class SPACE_API ASSItem : public AActor, public ISSInteractable
{
	GENERATED_BODY()

public:
	ASSItem();

	/** Name shown in HUD/inventory widgets. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Item")
	FText DisplayName;

	//~ ISSInteractable — server-side: try to enter the interactor's inventory
	virtual void Interact_Implementation(ASSCharacter* Interactor) override;

	/** Server-side. Called by the inventory when this item enters a slot. */
	void OnPickedUp(ASSCharacter* NewHolder);

	/** Server-side. Called by the inventory when this item is dropped. */
	void OnDropped(const FVector& DropLocation, const FVector& Impulse);

	ASSCharacter* GetHoldingCharacter() const { return HoldingCharacter; }
	bool IsHeld() const { return HoldingCharacter != nullptr; }

	UStaticMeshComponent* GetMesh() const { return Mesh; }

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Item")
	TObjectPtr<UStaticMeshComponent> Mesh;

	/** Who is carrying this item; null while loose in the world. */
	UPROPERTY(ReplicatedUsing = OnRep_HoldingCharacter)
	TObjectPtr<ASSCharacter> HoldingCharacter;

	UFUNCTION()
	void OnRep_HoldingCharacter();

	/** Applies the local-side consequences of being held/loose (physics, visibility). */
	void ApplyHeldState(bool bHeld);

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
