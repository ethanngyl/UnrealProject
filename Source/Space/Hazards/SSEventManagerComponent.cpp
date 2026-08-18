// SpaceStationCoop

#include "Hazards/SSEventManagerComponent.h"
#include "Hazards/SSStationEvent.h"
#include "Hazards/SSBuiltinStationEvents.h"
#include "Core/SSGameState.h"
#include "Engine/World.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"

USSEventManagerComponent::USSEventManagerComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);

	// Default pool; a GameState Blueprint can override this list in-editor.
	EventClasses.Add(USSEvent_PowerSurge::StaticClass());
	EventClasses.Add(USSEvent_OxygenLeak::StaticClass());
	EventClasses.Add(USSEvent_GeneratorMalfunction::StaticClass());
}

void USSEventManagerComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(USSEventManagerComponent, Announcement);
}

void USSEventManagerComponent::BeginPlay()
{
	Super::BeginPlay();

	AActor* Owner = GetOwner();
	if (Owner != nullptr && Owner->HasAuthority() && bEventsEnabled)
	{
		const float FirstDelay = InitialGracePeriod + FMath::FRandRange(MinEventInterval, MaxEventInterval);
		GetWorld()->GetTimerManager().SetTimer(
			NextEventTimer, this, &USSEventManagerComponent::FireRandomEvent, FirstDelay, /*bLoop=*/false);
	}
}

void USSEventManagerComponent::ScheduleNextEvent()
{
	if (!bEventsEnabled)
	{
		return;
	}

	const float Delay = FMath::FRandRange(MinEventInterval, FMath::Max(MinEventInterval, MaxEventInterval));
	GetWorld()->GetTimerManager().SetTimer(
		NextEventTimer, this, &USSEventManagerComponent::FireRandomEvent, Delay, /*bLoop=*/false);
}

void USSEventManagerComponent::FireRandomEvent()
{
	const ASSGameState* GameState = Cast<ASSGameState>(GetOwner());
	if (GameState == nullptr || GameState->IsStationLost())
	{
		return; // the station already lost; no need to kick it
	}

	// Weighted pick over valid classes
	float TotalWeight = 0.f;
	for (const TSubclassOf<USSStationEvent>& EventClass : EventClasses)
	{
		if (EventClass != nullptr)
		{
			TotalWeight += FMath::Max(0.f, EventClass.GetDefaultObject()->Weight);
		}
	}

	if (TotalWeight > 0.f)
	{
		float Roll = FMath::FRandRange(0.f, TotalWeight);
		for (const TSubclassOf<USSStationEvent>& EventClass : EventClasses)
		{
			if (EventClass == nullptr)
			{
				continue;
			}
			Roll -= FMath::Max(0.f, EventClass.GetDefaultObject()->Weight);
			if (Roll <= 0.f)
			{
				StartEvent(EventClass);
				break;
			}
		}
	}

	ScheduleNextEvent();
}

void USSEventManagerComponent::TriggerEventNow(TSubclassOf<USSStationEvent> EventClass)
{
	AActor* Owner = GetOwner();
	if (Owner != nullptr && Owner->HasAuthority() && EventClass != nullptr)
	{
		StartEvent(EventClass);
	}
}

void USSEventManagerComponent::StartEvent(TSubclassOf<USSStationEvent> EventClass)
{
	USSStationEvent* Event = NewObject<USSStationEvent>(this, EventClass);
	if (Event == nullptr)
	{
		return;
	}

	ActiveEvents.Add(Event);
	Event->Start(this);
	Announce(Event->DisplayName);

	if (Event->Duration > 0.f)
	{
		FTimerHandle EndTimer;
		GetWorld()->GetTimerManager().SetTimer(
			EndTimer,
			FTimerDelegate::CreateUObject(this, &USSEventManagerComponent::EndEvent, Event),
			Event->Duration, /*bLoop=*/false);
	}
	else
	{
		ActiveEvents.Remove(Event); // one-shot: effect applied, done
	}
}

void USSEventManagerComponent::EndEvent(USSStationEvent* Event)
{
	if (Event == nullptr)
	{
		return;
	}

	Event->End();
	Announce(FText::Format(
		NSLOCTEXT("SS", "EventEndedFmt", "{0} — contained"), Event->DisplayName));
	ActiveEvents.Remove(Event);
}

void USSEventManagerComponent::Announce(const FText& Text)
{
	Announcement.Text = Text;
	Announcement.Sequence++;
	// Listen-server host gets no OnRep for its own writes; notify directly
	OnRep_Announcement();
}

void USSEventManagerComponent::OnRep_Announcement()
{
	OnEventAnnounced.Broadcast(Announcement.Text);
}
