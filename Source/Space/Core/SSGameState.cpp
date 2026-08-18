// SpaceStationCoop

#include "Core/SSGameState.h"
#include "Hazards/SSEventManagerComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerState.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"

ASSGameState::ASSGameState()
{
	EventManager = CreateDefaultSubobject<USSEventManagerComponent>(TEXT("EventManager"));
}

void ASSGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ASSGameState, Power);
	DOREPLIFETIME(ASSGameState, Oxygen);
	DOREPLIFETIME(ASSGameState, bStationLost);
}

void ASSGameState::BeginPlay()
{
	Super::BeginPlay();

	if (HasAuthority())
	{
		Power = MaxPower;
		Oxygen = MaxOxygen;
		OnRep_Power();
		OnRep_Oxygen();
		GetWorld()->GetTimerManager().SetTimer(
			ResourceTimer, this, &ASSGameState::TickResources, ResourceTickInterval, /*bLoop=*/true);
	}
}

void ASSGameState::AddPower(float Amount)
{
	if (!HasAuthority() || Amount <= 0.f || bStationLost)
	{
		return;
	}

	Power = FMath::Clamp(Power + Amount, 0.f, MaxPower);
	OnRep_Power();
}

void ASSGameState::DrainPower(float Amount)
{
	if (!HasAuthority() || Amount <= 0.f)
	{
		return;
	}

	Power = FMath::Clamp(Power - Amount, 0.f, MaxPower);
	OnRep_Power();
}

void ASSGameState::DrainOxygen(float Amount)
{
	if (!HasAuthority() || Amount <= 0.f)
	{
		return;
	}

	Oxygen = FMath::Clamp(Oxygen - Amount, 0.f, MaxOxygen);
	OnRep_Oxygen();
}

void ASSGameState::AddExtraOxygenDrain(float PerSecond)
{
	if (HasAuthority() && PerSecond > 0.f)
	{
		ExtraOxygenDrainPerSecond += PerSecond;
	}
}

void ASSGameState::RemoveExtraOxygenDrain(float PerSecond)
{
	if (HasAuthority() && PerSecond > 0.f)
	{
		ExtraOxygenDrainPerSecond = FMath::Max(0.f, ExtraOxygenDrainPerSecond - PerSecond);
	}
}

void ASSGameState::TickResources()
{
	if (bStationLost)
	{
		return;
	}

	const float DeltaSeconds = ResourceTickInterval;

	Power = FMath::Clamp(Power - BasePowerDrainPerSecond * DeltaSeconds, 0.f, MaxPower);
	OnRep_Power();

	float OxygenDelta = -(OxygenDrainPerCrewPerSecond * PlayerArray.Num() + ExtraOxygenDrainPerSecond) * DeltaSeconds;
	if (HasPower())
	{
		OxygenDelta += OxygenRegenPerSecond * DeltaSeconds;
	}
	Oxygen = FMath::Clamp(Oxygen + OxygenDelta, 0.f, MaxOxygen);
	OnRep_Oxygen();

	if (Oxygen <= 0.f)
	{
		bStationLost = true;
		OnRep_StationLost();
	}
}

void ASSGameState::OnRep_Power()
{
	OnPowerChanged.Broadcast(Power, MaxPower);
}

void ASSGameState::OnRep_Oxygen()
{
	OnOxygenChanged.Broadcast(Oxygen, MaxOxygen);
}

void ASSGameState::OnRep_StationLost()
{
	if (bStationLost)
	{
		OnStationLost.Broadcast();
	}
}
