// SpaceStationCoop

#include "Player/SSCharacter.h"
#include "Interaction/SSInteractable.h"
#include "Interaction/SSInventoryComponent.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputActionValue.h"
#include "InputMappingContext.h"
#include "Engine/HitResult.h"
#include "Engine/LocalPlayer.h"
#include "Engine/World.h"
#include "CollisionQueryParams.h"
#include "GameFramework/PlayerController.h"

ASSCharacter::ASSCharacter()
{
	Inventory = CreateDefaultSubobject<USSInventoryComponent>(TEXT("Inventory"));

	// Interaction inputs are pure C++ so no editor asset work is required.
	InteractAction = CreateDefaultSubobject<UInputAction>(TEXT("SS_IA_Interact"));
	InteractAction->ValueType = EInputActionValueType::Boolean;

	DropAction = CreateDefaultSubobject<UInputAction>(TEXT("SS_IA_Drop"));
	DropAction->ValueType = EInputActionValueType::Boolean;

	CycleSlotAction = CreateDefaultSubobject<UInputAction>(TEXT("SS_IA_CycleSlot"));
	CycleSlotAction->ValueType = EInputActionValueType::Axis1D;

	SelectSlot1Action = CreateDefaultSubobject<UInputAction>(TEXT("SS_IA_SelectSlot1"));
	SelectSlot1Action->ValueType = EInputActionValueType::Boolean;

	SelectSlot2Action = CreateDefaultSubobject<UInputAction>(TEXT("SS_IA_SelectSlot2"));
	SelectSlot2Action->ValueType = EInputActionValueType::Boolean;

	SelectSlot3Action = CreateDefaultSubobject<UInputAction>(TEXT("SS_IA_SelectSlot3"));
	SelectSlot3Action->ValueType = EInputActionValueType::Boolean;

	InteractionMappingContext = CreateDefaultSubobject<UInputMappingContext>(TEXT("SS_IMC_Interaction"));
	InteractionMappingContext->MapKey(InteractAction, EKeys::E);
	InteractionMappingContext->MapKey(DropAction, EKeys::Q);
	InteractionMappingContext->MapKey(CycleSlotAction, EKeys::MouseWheelAxis);
	InteractionMappingContext->MapKey(SelectSlot1Action, EKeys::One);
	InteractionMappingContext->MapKey(SelectSlot2Action, EKeys::Two);
	InteractionMappingContext->MapKey(SelectSlot3Action, EKeys::Three);
}

void ASSCharacter::NotifyControllerChanged()
{
	Super::NotifyControllerChanged();

	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
				ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(InteractionMappingContext, InteractionMappingPriority);
		}
	}
}

void ASSCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Started, this, &ASSCharacter::OnInteractPressed);
		EnhancedInputComponent->BindAction(DropAction, ETriggerEvent::Started, this, &ASSCharacter::OnDropPressed);
		EnhancedInputComponent->BindAction(CycleSlotAction, ETriggerEvent::Triggered, this, &ASSCharacter::OnCycleSlot);
		EnhancedInputComponent->BindAction(SelectSlot1Action, ETriggerEvent::Started, this, &ASSCharacter::OnSelectSlot1);
		EnhancedInputComponent->BindAction(SelectSlot2Action, ETriggerEvent::Started, this, &ASSCharacter::OnSelectSlot2);
		EnhancedInputComponent->BindAction(SelectSlot3Action, ETriggerEvent::Started, this, &ASSCharacter::OnSelectSlot3);
	}
}

void ASSCharacter::OnInteractPressed()
{
	const UCameraComponent* Camera = GetFirstPersonCameraComponent();
	UWorld* World = GetWorld();
	if (Camera == nullptr || World == nullptr)
	{
		return;
	}

	const FVector Start = Camera->GetComponentLocation();
	const FVector End = Start + Camera->GetForwardVector() * InteractionRange;

	const FCollisionQueryParams Params(FName(TEXT("SSInteract")), /*bTraceComplex=*/false, this);
	FHitResult Hit;
	if (World->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
	{
		AActor* HitActor = Hit.GetActor();
		if (HitActor != nullptr && HitActor->Implements<USSInteractable>())
		{
			ServerInteract(HitActor);
		}
	}
}

bool ASSCharacter::ServerInteract_Validate(AActor* Target)
{
	// Reject only outright garbage; range failures are lag, not cheating,
	// and are handled leniently in the implementation.
	return true;
}

void ASSCharacter::ServerInteract_Implementation(AActor* Target)
{
	if (Target == nullptr || !Target->Implements<USSInteractable>())
	{
		return;
	}

	const float MaxDistance = InteractionRange * ServerRangeSlack;
	if (FVector::DistSquared(GetActorLocation(), Target->GetActorLocation()) > FMath::Square(MaxDistance))
	{
		return;
	}

	ISSInteractable::Execute_Interact(Target, this);
}

void ASSCharacter::OnDropPressed()
{
	if (Inventory != nullptr)
	{
		ServerDropSlot(Inventory->GetActiveSlot());
	}
}

bool ASSCharacter::ServerDropSlot_Validate(int32 SlotIndex)
{
	return Inventory == nullptr || (SlotIndex >= 0 && SlotIndex < Inventory->MaxSlots);
}

void ASSCharacter::ServerDropSlot_Implementation(int32 SlotIndex)
{
	if (Inventory != nullptr)
	{
		Inventory->DropSlot(SlotIndex);
	}
}

void ASSCharacter::OnCycleSlot(const FInputActionValue& Value)
{
	if (Inventory != nullptr)
	{
		const float Axis = Value.Get<float>();
		// Wheel up -> previous slot, wheel down -> next slot
		Inventory->CycleSlot(Axis < 0.f ? 1 : -1);
	}
}

void ASSCharacter::OnSelectSlot1()
{
	if (Inventory != nullptr)
	{
		Inventory->SelectSlot(0);
	}
}

void ASSCharacter::OnSelectSlot2()
{
	if (Inventory != nullptr)
	{
		Inventory->SelectSlot(1);
	}
}

void ASSCharacter::OnSelectSlot3()
{
	if (Inventory != nullptr)
	{
		Inventory->SelectSlot(2);
	}
}
