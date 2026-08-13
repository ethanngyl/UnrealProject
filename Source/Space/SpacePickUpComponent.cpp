// Copyright Epic Games, Inc. All Rights Reserved.

#include "SpacePickUpComponent.h"

USpacePickUpComponent::USpacePickUpComponent()
{
	// Setup the Sphere Collision
	SphereRadius = 32.f;
}

void USpacePickUpComponent::BeginPlay()
{
	Super::BeginPlay();

	// Register our Overlap Event
	OnComponentBeginOverlap.AddDynamic(this, &USpacePickUpComponent::OnSphereBeginOverlap);
}

void USpacePickUpComponent::OnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// Checking if it is a First Person Character overlapping
	ASpaceCharacter* Character = Cast<ASpaceCharacter>(OtherActor);
	if(Character != nullptr)
	{
		// Notify that the actor is being picked up
		OnPickUp.Broadcast(Character);

		// Unregister from the Overlap Event so it is no longer triggered
		OnComponentBeginOverlap.RemoveAll(this);
	}
}
