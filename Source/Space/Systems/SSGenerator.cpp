// SpaceStationCoop

#include "Systems/SSGenerator.h"
#include "Systems/SSStationSystemComponent.h"
#include "Core/SSGameState.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"

ASSGenerator::ASSGenerator()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetCollisionProfileName(TEXT("BlockAll"));
	RootComponent = Mesh;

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
