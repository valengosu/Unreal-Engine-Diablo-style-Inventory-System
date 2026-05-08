// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
//#include "Engine/StaticMesh.h"
#include "MyItemConfig.generated.h"

/**
 * 
 */
UENUM(BlueprintType)
enum class EItemType : uint8
{
	Weapon      = 0,
	Cloak       = 1,
	Consumable  = 2,
};

UCLASS(BlueprintType)
class INVENTORY_API UMyItemConfig : public UPrimaryDataAsset
{
	GENERATED_BODY()
public:
	virtual FPrimaryAssetId GetPrimaryAssetId() const override
	{
		// 第一个参数：自定义的 Primary Asset Type（推荐用语义化的名字）
		// 第二个参数：资产的文件名（GetFName() 自动获取当前数据资产的名字，如 DA_Sword）
		return FPrimaryAssetId(FPrimaryAssetType(TEXT("Item")), GetFName());
	}
public:
	UPROPERTY(EditDefaultsOnly, Category="ItemConfig")
	FIntPoint IconSize;
	
	UPROPERTY(EditDefaultsOnly, Category="ItemConfig")
	TObjectPtr<UTexture2D> Icon;
	
	UPROPERTY(EditDefaultsOnly, Category="ItemConfig")
	EItemType IconType = EItemType::Consumable;
	
	UPROPERTY(EditDefaultsOnly, Category="ItemConfig")
	TObjectPtr<USkeletalMesh> EquipSkeletalMesh;
	
	UPROPERTY(EditDefaultsOnly, Category="ItemConfig")
	TObjectPtr<UStaticMesh> EquipStaticMesh;
};
