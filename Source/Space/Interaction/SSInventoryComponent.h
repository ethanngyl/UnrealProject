// SpaceStationCoop

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SSInventoryComponent.generated.h"

class ASSItem;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInventoryChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnActiveSlotChanged, int32, NewActiveSlot);

/**
 * Three-slot item inventory carried by a crew member.
 *
 * Ownership rules (per DEVELOPMENT.md networking standards):
 * - The Items array is server-authoritative and replicated; mutate it only on
 *   the server via TryPickUp / DropSlot (reached through the character's
 *   validated Server RPCs).
 * - ActiveSlot is purely local UI selection (wheel / 1-3). The chosen slot
 *   index is sent along with the drop request and re-validated server-side.
 * - UI listens to the delegates; nothing polls in Tick.
 */
UCLASS(ClassGroup = (SS), meta = (BlueprintSpawnableComponent))
class SPACE_API USSInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	USSInventoryComponent();

	/** Maximum number of carried items. */
	UPROPERTY(EditAnywhere, Category = "Inventory")
	int32 MaxSlots = 3;

	/** Fired on server and clients whenever slot contents change. */
	UPROPERTY(BlueprintAssignable, Category = "Inventory")
	FOnInventoryChanged OnInventoryChanged;

	/** Fired locally when the selected slot changes (HUD highlight). */
	UPROPERTY(BlueprintAssignable, Category = "Inventory")
	FOnActiveSlotChanged OnActiveSlotChanged;

	/** Server-side. Returns false when full or the item can't be taken. */
	bool TryPickUp(ASSItem* Item);

	/** Server-side. Drops the item in SlotIndex (no-op when empty/invalid). */
	void DropSlot(int32 SlotIndex);

	/** Local. Select a specific slot (0-based). */
	void SelectSlot(int32 SlotIndex);

	/** Local. Step the selection by +1/-1, wrapping around MaxSlots. */
	void CycleSlot(int32 Direction);

	int32 GetActiveSlot() const { return ActiveSlot; }

	UFUNCTION(BlueprintPure, Category = "Inventory")
	ASSItem* GetItemInSlot(int32 SlotIndex) const;

	UFUNCTION(BlueprintPure, Category = "Inventory")
	int32 GetNumItems() const { return Items.Num(); }

	UFUNCTION(BlueprintPure, Category = "Inventory")
	bool IsFull() const { return Items.Num() >= MaxSlots; }

protected:
	/** Held items, dense (slot = index). Server-authoritative. */
	UPROPERTY(ReplicatedUsing = OnRep_Items)
	TArray<TObjectPtr<ASSItem>> Items;

	/** Local-only selection; never replicated. */
	int32 ActiveSlot = 0;

	UFUNCTION()
	void OnRep_Items();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
