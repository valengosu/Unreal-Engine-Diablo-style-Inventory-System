// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/PrimaryAssetId.h"
#include "../../../../../../../Epic Games/UE_5.7/Engine/Source/Runtime/Core/Public/UObject/WeakObjectPtrTemplates.h"

#include "MyItem.generated.h"
class UMyItemConfig;

UCLASS()
class INVENTORY_API AMyItem : public AActor
{
	GENERATED_BODY()

public:
	AMyItem();

protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> MeshComponent;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USkeletalMeshComponent> SkeletalMeshComp;
	
public:
	UPROPERTY(EditDefaultsOnly, Category="ItemConfig")
	TObjectPtr<UMyItemConfig> MyItemConfig;
};
