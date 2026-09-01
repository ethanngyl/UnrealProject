// SpaceStationCoop

#include "Systems/SSGenerator.h"
#include "Systems/SSStationSystemComponent.h"
#include "Core/SSGameState.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"

ASSGenerator::ASSGenerator()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetCollisionProfileName(TEXT("BlockAll"));
	RootComponent = Mesh;

	// Grey-box default so the class is usable with zero content setup
	static ConstructorHelpers::FObjectFinder<UStaticMesh> DefaultCylinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	if (DefaultCylinder.Succeeded())
	{
		Mesh->SetStaticMesh(DefaultCylinder.Object);
		Mesh->SetRelativeScale3D(FVector(1.5f, 1.5f, 2.f));
	}

	System = CreateDefaultSubobject<USSStationSystemComponent>(TEXT("System"));
}

void ASSGenerator::BeginPlay()
{
	Super::BeginPlay();

	if (HasAuthority())
	{
		GetWorld()->GetTimerManager().SetTimer(
			GenerationTimer, this, &ASSGenerator::TickGeneration, GenerationTickInterval, /*bLoop=*/true);
	}
}

void ASSGenerator::TickGeneration()
{
	if (System == nullptr || !System->IsOperational())
	{
		return;
	}

	if (ASSGameState* GameState = GetWorld()->GetGameState<ASSGameState>())
	{
		GameState->AddPower(PowerPerSecond * GenerationTickInterval);
	}
}

void ASSGenerator::Interact_Implementation(ASSCharacter* Interactor)
{
	if (!HasAuthority() || System == nullptr)
	{
		return;
	}

	System->Repair(RepairPerInteract);
}
