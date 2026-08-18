// SpaceStationCoop

#include "Systems/SSStationSystemComponent.h"
#include "Engine/World.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"

USSStationSystemComponent::USSStationSystemComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
}

void USSStationSystemComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(USSStationSystemComponent, Health);
	DOREPLIFETIME(USSStationSystemComponent, bOperational);
}

void USSStationSystemComponent::BeginPlay()
{
	Super::BeginPlay();

	AActor* Owner = GetOwner();
	if (Owner != nullptr && Owner->HasAuthority())
	{
		Health = MaxHealth;
		OnRep_Health();
		GetWorld()->GetTimerManager().SetTimer(
			DegradeTimer, this, &USSStationSystemComponent::TickDegrade, DegradeTickInterval, /*bLoop=*/true);
	}
}

void USSStationSystemComponent::TickDegrade()
{
	if (!bOperational)
	{
		return; // broken machines don't wear further; they wait for a hero
	}

	ApplyDamage(DegradePerSecond * DegradeTickInterval);
}

void USSStationSystemComponent::ApplyDamage(float Amount)
{
	AActor* Owner = GetOwner();
	if (Owner == nullptr || !Owner->HasAuthority() || Amount <= 0.f)
	{
		return;
	}

	Health = FMath::Clamp(Health - Amount, 0.f, MaxHealth);
	OnRep_Health();

	if (Health <= 0.f)
	{
		SetOperational(false);
	}
}

void USSStationSystemComponent::Repair(float Amount)
{
	AActor* Owner = GetOwner();
	if (Owner == nullptr || !Owner->HasAuthority() || Amount <= 0.f)
	{
		return;
	}

	Health = FMath::Clamp(Health + Amount, 0.f, MaxHealth);
	OnRep_Health();

	if (!bOperational && Health >= RestartHealthThreshold)
	{
		SetOperational(true);
	}
}

void USSStationSystemComponent::SetOperational(bool bNewOperational)
{
	if (bOperational != bNewOperational)
	{
		bOperational = bNewOperational;
		OnRep_Operational();
	}
}

void USSStationSystemComponent::OnRep_Health()
{
	OnHealthChanged.Broadcast(Health, MaxHealth);
}

void USSStationSystemComponent::OnRep_Operational()
{
	OnOperationalChanged.Broadcast(bOperational);
}
