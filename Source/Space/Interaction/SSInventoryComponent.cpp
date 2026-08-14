// SpaceStationCoop

#include "Interaction/SSInventoryComponent.h"
#include "Interaction/SSItem.h"
#include "Player/SSCharacter.h"
#include "Net/UnrealNetwork.h"

USSInventoryComponent::USSInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

void USSInventoryComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(USSInventoryComponent, Items);
}

bool USSInventoryComponent::TryPickUp(ASSItem* Item)
{
	ASSCharacter* Character = Cast<ASSCharacter>(GetOwner());
	if (Character == nullptr || !Character->HasAuthority())
	{
		return false;
	}

	if (Item == nullptr || Item->IsHeld() || IsFull())
	{
		return false;
	}

	Items.Add(Item);
	Item->OnPickedUp(Character);
	// Listen-server host doesn't get OnReps for its own state; notify directly
	OnRep_Items();
	return true;
}

void USSInventoryComponent::DropSlot(int32 SlotIndex)
{
	ASSCharacter* Character = Cast<ASSCharacter>(GetOwner());
	if (Character == nullptr || !Character->HasAuthority())
	{
		return;
	}

	if (!Items.IsValidIndex(SlotIndex))
	{
		return;
	}

	ASSItem* Item = Items[SlotIndex];
	Items.RemoveAt(SlotIndex);

	if (Item != nullptr)
	{
		const FVector Forward = Character->GetActorForwardVector();
		const FVector DropLocation =
			Character->GetActorLocation() + Forward * Character->DropDistance;
		Item->OnDropped(DropLocation, Forward * Character->DropImpulseSpeed);
	}

	OnRep_Items();
}

void USSInventoryComponent::SelectSlot(int32 SlotIndex)
{
	if (SlotIndex < 0 || SlotIndex >= MaxSlots || SlotIndex == ActiveSlot)
	{
		return;
	}

	ActiveSlot = SlotIndex;
	OnActiveSlotChanged.Broadcast(ActiveSlot);
}

void USSInventoryComponent::CycleSlot(int32 Direction)
{
	if (MaxSlots <= 0 || Direction == 0)
	{
		return;
	}

	const int32 Step = Direction > 0 ? 1 : -1;
	ActiveSlot = (ActiveSlot + Step + MaxSlots) % MaxSlots;
	OnActiveSlotChanged.Broadcast(ActiveSlot);
}

ASSItem* USSInventoryComponent::GetItemInSlot(int32 SlotIndex) const
{
	return Items.IsValidIndex(SlotIndex) ? Items[SlotIndex] : nullptr;
}

void USSInventoryComponent::OnRep_Items()
{
	OnInventoryChanged.Broadcast();
}
