// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/Image.h"  
#include "Blueprint/UserWidget.h"
#include "Components/SizeBox.h"
#include "MyInventoryComponent.h"
#include "MyIconWidget.generated.h"

class UMyItemConfig;
class UMyInventoryWidget;
/**
 * 
 */
UCLASS()
class INVENTORY_API UMyIconWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent, UDragDropOperation*& OutOperation) override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	bool IsEquipped() const;
	bool IsEquipment() const;
	
	UPROPERTY(meta = (BindWidget))
	UImage* IconImage;
	
	UPROPERTY(meta = (BindWidget))
	USizeBox* IconSizeBox;
	
	int InstanceId;
		
	UMyItemConfig *MyItemConfig;
	TArray<FInventoryGrid> ItemOccupiedArea;
	TObjectPtr<UMyInventoryWidget> MyInventoryWidget;
	
	FVector2D OnBagLocalSize = FVector2D::ZeroVector;
public:
	//For Drag Logic only begin:
	static float DeltaLength;
	
	FVector2D LastDragPos;
	bool isVisual = false;
	TArray<FInventoryGrid> OverlapArea;
	//For Drag Logic only end:
};
