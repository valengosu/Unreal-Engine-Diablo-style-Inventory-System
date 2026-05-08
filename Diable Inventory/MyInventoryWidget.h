// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "../../../../../../../Epic Games/UE_5.7/Engine/Source/Runtime/Core/Public/UObject/WeakObjectPtrTemplates.h"
#include "Blueprint/UserWidget.h"
#include "MyInventoryWidget.generated.h"

/**
 * 
 */
class AMyPlayerController;
class UMyInventoryComponent;
struct FInventoryGrid;
class UButton;
class UWrapBox;
class UMyGrid;
class UImage;
class UMyEquipmentSlot;
class UMyItemConfig;
class AAvatarCaptureActor;
class TextureRenderTarget2D;
class UMyIconWidget;
class UCanvasPanel;

UCLASS()
class INVENTORY_API UMyInventoryWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	virtual void NativeConstruct() override;
	void TryBindInventory();
	void RenderIconWidgets();
	void RenderIconWidget(UMyIconWidget *MyIconWidget);
	
	void GetOverlapGrids(const FGeometry& IconGeo, TArray<FInventoryGrid> &OverlapArea);
	void SetOverlapGridsState(const TArray<FInventoryGrid> &OverlapArea);
	void ClearOverlapGridsState(const TArray<FInventoryGrid> &OverlapArea);
	
	void ClearEquipmentSlotsState();
	void SetEquipmentSlotsState(const UMyIconWidget *VisualIconWidget);
	
	void DetachIconWidget(UMyIconWidget *IconWidget);
	void AttachIconWidget(UMyIconWidget *IconWidget);
	
	bool isRenderIconWidget = false;
	
	void RenderIconWidgetOnBag(UMyIconWidget *MyIconWidget);
	void RenderIconWidgetOnEquipSlot(UMyIconWidget *MyIconWidget);
	
	UFUNCTION()
	void BtnCloseClicked();
	
	UFUNCTION()
	void AddIconWidget(int InstanceId, FPrimaryAssetId ItemConfigId, const TArray<FInventoryGrid> &ItemOccupiedArea);
	
	UFUNCTION()
	void DragIconWidget(int InstanceId, const TArray<FInventoryGrid> &ItemOccupiedArea);
	
	UFUNCTION()
	void RemoveItemWidget(int InstanceId);
	
	UPROPERTY()
	TWeakObjectPtr<AMyPlayerController> MyPlayerController;
	
	UPROPERTY()
	TWeakObjectPtr<UMyInventoryComponent> MyInventoryComponent;

	UPROPERTY(EditAnywhere, Category = "MyInventory")
	TSubclassOf<UMyGrid> MyGridClass;
	
	UPROPERTY(EditAnywhere, Category = "MyInventory")
	TSubclassOf<UMyIconWidget> UMyIconWidgetClass;
	
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
	
public:
	UPROPERTY(meta = (BindWidget))
	UButton* BtnClose;
	
	UPROPERTY(meta = (BindWidget))
	UWrapBox* GridWrapBox;
	
	UPROPERTY(meta = (BindWidget))
	UCanvasPanel* ScreenCanvas;
	
	UPROPERTY(meta = (BindWidget))
	UImage* BagArea;
	
	UPROPERTY(meta = (BindWidget))
	UImage* AvatarViewPort;
	 
	UPROPERTY(meta = (BindWidget))
	UMyEquipmentSlot* WeaponSlot;
	
	UPROPERTY(meta = (BindWidget))
	UMyEquipmentSlot* CloakSlot;

private:
	void GetLocalPosAndSizeFromGrids(const TArray<FInventoryGrid>& Grids, FVector2D& OutPos, FVector2D& OutSize);
	
	TArray<TObjectPtr<UMyEquipmentSlot>> EquipmentSlots;
	TArray<TArray<TObjectPtr<UMyGrid>>> UMyGrids;
	TArray<TObjectPtr<UMyIconWidget>> UMyIconWidgetArray;
	
	UMyIconWidget *GetIconWidget(int InstanceId);
	bool IsWidgetsIntersect(const UWidget *WidgetA, const UWidget *WidgetB);
};
