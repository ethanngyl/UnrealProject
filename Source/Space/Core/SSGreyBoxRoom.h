// SpaceStationCoop

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SSGreyBoxRoom.generated.h"

class UPointLightComponent;
class UStaticMeshComponent;

/**
 * A self-building grey-box room: floor, four walls, ceiling and four lights,
 * sized by RoomSize. Drop one into an empty level and the station exists —
 * no modeling, no BSP, no art pass (the mechanics haven't earned one yet).
 *
 * Everything rebuilds in OnConstruction, so resizing in the editor updates
 * the room live. Purely static scenery: no replication needed.
 */
UCLASS()
class SPACE_API ASSGreyBoxRoom : public AActor
{
	GENERATED_BODY()

public:
	ASSGreyBoxRoom();

	/** Interior size in cm: X = depth, Y = width, Z = ceiling height. */
	UPROPERTY(EditAnywhere, Category = "Room", meta = (ClampMin = "400"))
	FVector RoomSize = FVector(2400.f, 2400.f, 500.f);

	/** Thickness of floor/walls/ceiling slabs (cm). */
	UPROPERTY(EditAnywhere, Category = "Room", meta = (ClampMin = "10"))
	float WallThickness = 20.f;

	/** Untick to play with the lid off (handy for editor overview). */
	UPROPERTY(EditAnywhere, Category = "Room")
	bool bBuildCeiling = true;

	/** Brightness of the four room lights (candela). */
	UPROPERTY(EditAnywhere, Category = "Room")
	float LightIntensity = 5000.f;

	virtual void OnConstruction(const FTransform& Transform) override;

protected:
	UPROPERTY(VisibleAnywhere, Category = "Room")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, Category = "Room")
	TObjectPtr<UStaticMeshComponent> Floor;

	UPROPERTY(VisibleAnywhere, Category = "Room")
	TObjectPtr<UStaticMeshComponent> Ceiling;

	UPROPERTY(VisibleAnywhere, Category = "Room")
	TObjectPtr<UStaticMeshComponent> WallNorth;

	UPROPERTY(VisibleAnywhere, Category = "Room")
	TObjectPtr<UStaticMeshComponent> WallSouth;

	UPROPERTY(VisibleAnywhere, Category = "Room")
	TObjectPtr<UStaticMeshComponent> WallEast;

	UPROPERTY(VisibleAnywhere, Category = "Room")
	TObjectPtr<UStaticMeshComponent> WallWest;

	UPROPERTY(VisibleAnywhere, Category = "Room")
	TObjectPtr<UPointLightComponent> LightA;

	UPROPERTY(VisibleAnywhere, Category = "Room")
	TObjectPtr<UPointLightComponent> LightB;

	UPROPERTY(VisibleAnywhere, Category = "Room")
	TObjectPtr<UPointLightComponent> LightC;

	UPROPERTY(VisibleAnywhere, Category = "Room")
	TObjectPtr<UPointLightComponent> LightD;
};
