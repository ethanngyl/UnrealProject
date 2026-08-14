// SpaceStationCoop

#pragma once

#include "CoreMinimal.h"
#include "SpaceCharacter.h"
#include "SSCharacter.generated.h"

class UInputAction;
class UInputMappingContext;
class USSInventoryComponent;
struct FInputActionValue;

/**
 * A crew member. Extends the template first-person character (WASD + mouse
 * look + jump, wired in BP_FirstPersonCharacter) with:
 *  - E : interact / pick up   (client trace -> validated Server RPC)
 *  - Q : drop the active item (validated Server RPC)
 *  - 1-3 / mouse wheel : select inventory slot (local UI state)
 *
 * The interaction input actions and their key mappings are built in C++ so
 * the feature works without authoring input assets; movement stays on the
 * template's data assets.
 */
UCLASS()
class SPACE_API ASSCharacter : public ASpaceCharacter
{
	GENERATED_BODY()

public:
	ASSCharacter();

	USSInventoryComponent* GetInventory() const { return Inventory; }

	/** How far (cm) a crew member can reach interactables. */
	UPROPERTY(EditAnywhere, Category = "Interaction")
	float InteractionRange = 250.f;

	/** Multiplier on InteractionRange for the server-side re-check, absorbing latency. */
	UPROPERTY(EditAnywhere, Category = "Interaction")
	float ServerRangeSlack = 1.5f;

	/** How far in front of the character dropped items appear (cm). */
	UPROPERTY(EditAnywhere, Category = "Interaction")
	float DropDistance = 80.f;

	/** Forward speed given to dropped items (cm/s). */
	UPROPERTY(EditAnywhere, Category = "Interaction")
	float DropImpulseSpeed = 300.f;

protected:
	virtual void NotifyControllerChanged() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	/** Client-side: trace from the camera and ask the server to interact. */
	void OnInteractPressed();
	void OnDropPressed();
	void OnCycleSlot(const FInputActionValue& Value);
	void OnSelectSlot1();
	void OnSelectSlot2();
	void OnSelectSlot3();

	/** Server re-validates range and interface before executing. */
	UFUNCTION(Server, Reliable, WithValidation)
	void ServerInteract(AActor* Target);

	UFUNCTION(Server, Reliable, WithValidation)
	void ServerDropSlot(int32 SlotIndex);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USSInventoryComponent> Inventory;

	/** Priority of the interaction mapping context (movement=0, weapon fire=1). */
	static constexpr int32 InteractionMappingPriority = 2;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> InteractionMappingContext;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> InteractAction;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> DropAction;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> CycleSlotAction;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> SelectSlot1Action;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> SelectSlot2Action;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> SelectSlot3Action;
};
