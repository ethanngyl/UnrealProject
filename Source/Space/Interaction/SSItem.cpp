// SpaceStationCoop

#include "Interaction/SSItem.h"
#include "Player/SSCharacter.h"
#include "Interaction/SSInventoryComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Net/UnrealNetwork.h"
#include "UObject/ConstructorHelpers.h"

ASSItem::ASSItem()
{
	PrimaryActorTick.bCanEverTick = false;

	bReplicates = true;
	SetReplicatingMovement(true);

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetSimulatePhysics(true);
	Mesh->SetCollisionProfileName(TEXT("PhysicsActor"));
	RootComponent = Mesh;

	// Grey-box default so the class is usable with zero content setup;
	// Blueprint subclasses override with real meshes later
	static ConstructorHelpers::FObjectFinder<UStaticMesh> DefaultCube(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (DefaultCube.Succeeded())
	{
		Mesh->SetStaticMesh(DefaultCube.Object);
		Mesh->SetRelativeScale3D(FVector(0.3f));
	}

	DisplayName = NSLOCTEXT("SS", "DefaultItemName", "Suspicious Cargo");
}

void ASSItem::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ASSItem, HoldingCharacter);
}

void ASSItem::Interact_Implementation(ASSCharacter* Interactor)
{
	if (!HasAuthority() || Interactor == nullptr || IsHeld())
	{
		return;
	}

	if (USSInventoryComponent* Inventory = Interactor->GetInventory())
	{
		Inventory->TryPickUp(this);
	}
}

void ASSItem::OnPickedUp(ASSCharacter* NewHolder)
{
	check(HasAuthority());
	HoldingCharacter = NewHolder;
	ApplyHeldState(true);
	// Follow the carrier so relevancy and late-join sync come for free
	AttachToActor(NewHolder, FAttachmentTransformRules::SnapToTargetNotIncludingScale);
}

void ASSItem::OnDropped(const FVector& DropLocation, const FVector& Impulse)
{
	check(HasAuthority());
	HoldingCharacter = nullptr;
	DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	SetActorLocation(DropLocation, false, nullptr, ETeleportType::TeleportPhysics);
	ApplyHeldState(false);

	if (Mesh != nullptr)
	{
		Mesh->AddImpulse(Impulse, NAME_None, /*bVelChange=*/true);
	}
}

void ASSItem::OnRep_HoldingCharacter()
{
	ApplyHeldState(IsHeld());
}

void ASSItem::ApplyHeldState(bool bHeld)
{
	if (Mesh != nullptr)
	{
		Mesh->SetSimulatePhysics(!bHeld);
	}
	SetActorEnableCollision(!bHeld);
	SetActorHiddenInGame(bHeld);
}
