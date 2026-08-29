// SpaceStationCoop

#include "Core/SSGreyBoxRoom.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	// The engine's built-in 100x100x100 cube; scaled into slabs below.
	constexpr float BaseCubeSize = 100.f;
}

ASSGreyBoxRoom::ASSGreyBoxRoom()
{
	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));

	const TCHAR* MeshNames[] = { TEXT("Floor"), TEXT("Ceiling"), TEXT("WallNorth"), TEXT("WallSouth"), TEXT("WallEast"), TEXT("WallWest") };
	TObjectPtr<UStaticMeshComponent>* MeshSlots[] = { &Floor, &Ceiling, &WallNorth, &WallSouth, &WallEast, &WallWest };
	for (int32 Index = 0; Index < UE_ARRAY_COUNT(MeshSlots); ++Index)
	{
		UStaticMeshComponent* Mesh = CreateDefaultSubobject<UStaticMeshComponent>(MeshNames[Index]);
		Mesh->SetupAttachment(Root);
		if (CubeMesh.Succeeded())
		{
			Mesh->SetStaticMesh(CubeMesh.Object);
		}
		*MeshSlots[Index] = Mesh;
	}

	const TCHAR* LightNames[] = { TEXT("LightA"), TEXT("LightB"), TEXT("LightC"), TEXT("LightD") };
	TObjectPtr<UPointLightComponent>* LightSlots[] = { &LightA, &LightB, &LightC, &LightD };
	for (int32 Index = 0; Index < UE_ARRAY_COUNT(LightSlots); ++Index)
	{
		UPointLightComponent* Light = CreateDefaultSubobject<UPointLightComponent>(LightNames[Index]);
		Light->SetupAttachment(Root);
		// Project renders with dynamic lighting only (r.AllowStaticLighting=False)
		Light->SetMobility(EComponentMobility::Movable);
		*LightSlots[Index] = Light;
	}
}

void ASSGreyBoxRoom::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	const FVector Size(
		FMath::Max(RoomSize.X, 400.f),
		FMath::Max(RoomSize.Y, 400.f),
		FMath::Max(RoomSize.Z, 400.f));
	const float Thickness = FMath::Max(WallThickness, 10.f);

	auto PlaceSlab = [](UStaticMeshComponent* Mesh, const FVector& Center, const FVector& SlabSize)
	{
		if (Mesh != nullptr)
		{
			Mesh->SetRelativeLocation(Center);
			Mesh->SetRelativeScale3D(SlabSize / BaseCubeSize);
		}
	};

	// Floor top sits at the actor's Z=0, so a PlayerStart at small +Z works.
	PlaceSlab(Floor, FVector(0.f, 0.f, -Thickness * 0.5f), FVector(Size.X + 2.f * Thickness, Size.Y + 2.f * Thickness, Thickness));
	PlaceSlab(Ceiling, FVector(0.f, 0.f, Size.Z + Thickness * 0.5f), FVector(Size.X + 2.f * Thickness, Size.Y + 2.f * Thickness, Thickness));
	if (Ceiling != nullptr)
	{
		Ceiling->SetVisibility(bBuildCeiling);
		Ceiling->SetCollisionEnabled(bBuildCeiling ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);
	}

	const float WallCenterZ = Size.Z * 0.5f;
	PlaceSlab(WallNorth, FVector((Size.X + Thickness) * 0.5f, 0.f, WallCenterZ), FVector(Thickness, Size.Y + 2.f * Thickness, Size.Z));
	PlaceSlab(WallSouth, FVector(-(Size.X + Thickness) * 0.5f, 0.f, WallCenterZ), FVector(Thickness, Size.Y + 2.f * Thickness, Size.Z));
	PlaceSlab(WallEast, FVector(0.f, (Size.Y + Thickness) * 0.5f, WallCenterZ), FVector(Size.X, Thickness, Size.Z));
	PlaceSlab(WallWest, FVector(0.f, -(Size.Y + Thickness) * 0.5f, WallCenterZ), FVector(Size.X, Thickness, Size.Z));

	// Four lights at the quarter points, just under the ceiling
	const float LightZ = Size.Z * 0.85f;
	const float LightRadius = FMath::Max(Size.X, Size.Y) * 0.9f;
	UPointLightComponent* Lights[] = { LightA, LightB, LightC, LightD };
	const FVector2D LightSigns[] = { {1.f, 1.f}, {1.f, -1.f}, {-1.f, 1.f}, {-1.f, -1.f} };
	for (int32 Index = 0; Index < UE_ARRAY_COUNT(Lights); ++Index)
	{
		if (Lights[Index] != nullptr)
		{
			Lights[Index]->SetRelativeLocation(FVector(
				LightSigns[Index].X * Size.X * 0.25f,
				LightSigns[Index].Y * Size.Y * 0.25f,
				LightZ));
			Lights[Index]->SetIntensity(LightIntensity);
			Lights[Index]->SetAttenuationRadius(LightRadius);
		}
	}
}
