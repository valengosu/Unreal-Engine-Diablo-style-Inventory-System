// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Image.h"  
#include "MyInventoryComponent.h"
#include "Blueprint/UserWidget.h"
#include "Components/SizeBox.h"
#include "MyGrid.generated.h"

/**
 * 
 */
UCLASS(BlueprintType, Blueprintable)
class INVENTORY_API UMyGrid : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	bool IsOccupied() const;
	
	UFUNCTION(BlueprintImplementableEvent)
	void SetOccupied();
	
	UFUNCTION(BlueprintImplementableEvent)
	void SetNormal();
	
	UFUNCTION(BlueprintImplementableEvent)
	void SetDisable();
	
	UFUNCTION(BlueprintCallable)
	void SetTexture(UTexture2D* InTexture);
	
public:
	UPROPERTY(meta = (BindWidget))
	UImage* BackGround;
	
	UPROPERTY(meta = (BindWidget))
	USizeBox* GridSize;
	
	TWeakObjectPtr<UMyInventoryComponent> MyInventoryComponent;	
	FInventoryGrid GridPos;
};
