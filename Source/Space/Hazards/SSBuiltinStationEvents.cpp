// SpaceStationCoop

#include "Hazards/SSBuiltinStationEvents.h"
#include "Core/SSGameState.h"
#include "Systems/SSGenerator.h"
#include "Systems/SSStationSystemComponent.h"
#include "EngineUtils.h"

USSEvent_PowerSurge::USSEvent_PowerSurge()
{
	DisplayName = NSLOCTEXT("SS", "EventPowerSurge", "Power surge!");
}

void USSEvent_PowerSurge::OnStarted_Implementation()
{
	if (ASSGameState* GameState = GetGameState())
	{
		GameState->DrainPower(PowerDrained);
	}
}

USSEvent_OxygenLeak::USSEvent_OxygenLeak()
{
	DisplayName = NSLOCTEXT("SS", "EventOxygenLeak", "Oxygen leak!");
	Duration = 20.f;
}

void USSEvent_OxygenLeak::OnStarted_Implementation()
{
	if (ASSGameState* GameState = GetGameState())
	{
		GameState->AddExtraOxygenDrain(ExtraOxygenDrainPerSecond);
	}
}

void USSEvent_OxygenLeak::OnEnded_Implementation()
{
	if (ASSGameState* GameState = GetGameState())
	{
		GameState->RemoveExtraOxygenDrain(ExtraOxygenDrainPerSecond);
	}
}

USSEvent_GeneratorMalfunction::USSEvent_GeneratorMalfunction()
{
	DisplayName = NSLOCTEXT("SS", "EventGeneratorMalfunction", "Generator malfunction!");
}

void USSEvent_GeneratorMalfunction::OnStarted_Implementation()
{
	UWorld* World = GetWorld();
	if (World == nullptr)
	{
		return;
	}

	TArray<ASSGenerator*> Generators;
	for (TActorIterator<ASSGenerator> It(World); It; ++It)
	{
		Generators.Add(*It);
	}

	if (Generators.Num() > 0)
	{
		ASSGenerator* Victim = Generators[FMath::RandRange(0, Generators.Num() - 1)];
		if (USSStationSystemComponent* System = Victim->GetSystem())
		{
			System->ApplyDamage(Damage);
		}
	}
}
