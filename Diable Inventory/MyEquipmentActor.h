// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyEquipmentActor.generated.h"

UCLASS()
class INVENTORY_API AMyEquipmentActor : public AActor
{
	GENERATED_BODY()

public:
	AMyEquipmentActor();
	
	virtual void BeginPlay() override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
	UPROPERTY(VisibleAnywhere)
	USceneComponent* Root;
	
	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* StaticMeshComp;
	
	UPROPERTY(VisibleAnywhere)
	USkeletalMeshComponent* SkeletalMeshComp;

	UPROPERTY(Replicated)
	FPrimaryAssetId AssetId;
	
	void EquipOnSkeletalMeshComponent(USkeletalMeshComponent* SkeletalMeshComponent);
};
