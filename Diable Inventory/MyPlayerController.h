// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MyPlayerController.generated.h"

class UInputMappingContext;
class UInputAction;
class UMyHUDWidget;
class UMyInventoryWidget;
class UMyItemConfig;
class UMyInventoryComponent;
/**
 * 
 */
UCLASS()
class AMyPlayerController : public APlayerController
{
	GENERATED_BODY()
	
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void OnPossess(APawn* InPawn) override;

public:
	void ShowUIMode(bool bo);
	UMyItemConfig* GetMyItemConfig(FPrimaryAssetId ItemConfigId);
	
private:
	void TryPickUp();
	void ToggleInventory();
	void TraceItem();
	
private:
	UPROPERTY(EditDefaultsOnly, Category = "MyInventory")
	TSubclassOf<UMyHUDWidget> MyHUDWidgetClass;
	
	UPROPERTY()
	TObjectPtr<UMyHUDWidget> MyHUDWidget;
	
	UPROPERTY(EditDefaultsOnly, Category = "MyInventory")
	TSubclassOf<UMyInventoryWidget> MyInventoryWdigetClass;
	
	UPROPERTY()
	TObjectPtr<UMyInventoryWidget> MyInventoryWdiget;

protected:

	UPROPERTY(EditDefaultsOnly, Category = "MyInventory")
	TArray<TObjectPtr<UInputMappingContext>> IMCs; 
	
	UPROPERTY(EditDefaultsOnly, Category = "MyInventory")
	TObjectPtr<UInputAction> PickUpAction;
	
	UPROPERTY(EditDefaultsOnly, Category = "MyInventory")
	TObjectPtr<UInputAction> ToggleInventoryAction;
	
	UPROPERTY(EditDefaultsOnly, Category = "MyInventory")
	TEnumAsByte<ECollisionChannel> channel;
	
	TWeakObjectPtr<AActor> TracedItem;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "MyInventory")
	TArray<TObjectPtr<UMyItemConfig>> AllItemConfigs;
};
