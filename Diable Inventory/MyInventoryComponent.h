// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Net/Serialization/FastArraySerializer.h"
#include "MyItemConfig.h"
#include "MyInventoryComponent.generated.h"

class AMyItem;
class UMyInventoryWidget;
class AMyEquipmentActor;
class AMyPlayerController;
struct FMyItemArray;

USTRUCT()
struct FInventoryGrid
{
	GENERATED_BODY()
	UPROPERTY()
	int32 X;
	UPROPERTY()
	int32 Y;
};

USTRUCT()
struct FMyItemEntry : public FFastArraySerializerItem
{
	GENERATED_BODY()
	
	UPROPERTY()
	FPrimaryAssetId ItemConfigId; 
	
	UPROPERTY()
	TArray<FInventoryGrid> ItemOccupiedArea;
	
	UPROPERTY()
	int InstanceId;
	
	//
	UPROPERTY()
	TObjectPtr<UMyItemConfig> MyItemConfig;
	//
	
	void PreReplicatedRemove(const FFastArraySerializer& Serializer);
	void PostReplicatedAdd(const FFastArraySerializer& Serializer);
	void PostReplicatedChange(const FFastArraySerializer& Serializer);
};

USTRUCT()
struct FMyItemArray: public FFastArraySerializer
{
	GENERATED_BODY()
	
	UPROPERTY()
	TArray<FMyItemEntry> MyItemEntryArray;
	
	bool NetDeltaSerialize(FNetDeltaSerializeInfo& DeltaParams)
	{
		//UE_LOG(LogTemp, Warning, TEXT("NetDeltaSerialize on %s"), *GetNameSafe(DeltaParams.Object));
		return FFastArraySerializer::FastArrayDeltaSerialize<FMyItemEntry, FMyItemArray>(MyItemEntryArray, DeltaParams, *this);
	}
	
	UPROPERTY(NotReplicated)
	TWeakObjectPtr<UMyInventoryWidget> MyInventoryWidget;
	
	UPROPERTY(NotReplicated)
	UMyInventoryComponent *MyInventoryComponent;
};

template<>
struct TStructOpsTypeTraits<FMyItemArray> : public TStructOpsTypeTraitsBase2<FMyItemArray>
{
	enum
	{
		WithNetDeltaSerializer = true,
	};
};
	
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class INVENTORY_API UMyInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UMyInventoryComponent();
	
	UFUNCTION(Server, Reliable)
	void ServerPickupItem(AMyItem* Item, const TArray<FInventoryGrid> &Result);
	
	UFUNCTION(Server, Reliable)
	void ServerDropOffItem(int InstanceId);

	UFUNCTION(Server, Reliable)
	void ServerDragItem(int InstanceId, const TArray<FInventoryGrid> &Result);
	
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
							   FActorComponentTickFunction* ThisTickFunction) override;
	
	bool TryGetSpace(FIntPoint Size, TArray<FInventoryGrid> &Result);
	bool GetItemArea(FIntPoint StartGrid, FIntPoint Size, TArray<FInventoryGrid> &Result);
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
	void SetGridsState(const int state, const TArray<FInventoryGrid> &Area);
	bool IsCanPlace(const TArray<FInventoryGrid> &Area);
	
	void AttachFMyItemEntry(const FMyItemEntry& Item);
	void DetachFMyItemEntry(const FMyItemEntry& Item);
	
	UFUNCTION()
	void OnRep_Equipped();
	
public:
	UPROPERTY(Replicated)
	FMyItemArray ItemArray;
	
	UPROPERTY(ReplicatedUsing = OnRep_Equipped)
	TArray<FPrimaryAssetId> EquippedItemAssetIds;
	
	UPROPERTY()
	TArray<AMyEquipmentActor*> EquippedActors;
	
	TArray<int> EquipmentArray;
	const int SizeX = 8;
	const int SizeY = 6;
	TArray<TArray<int>> Grids;
	
	static const int Occupied = 1;
	static const int UnOccupied = -1;
};
