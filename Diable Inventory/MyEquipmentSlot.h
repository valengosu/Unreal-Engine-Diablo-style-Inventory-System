#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MyItemConfig.h"
#include "MyEquipmentSlot.generated.h"

class UImage;
class USizeBox;
class UTexture2D;
/**
 * 
 */
UCLASS(BlueprintType, Blueprintable)
class INVENTORY_API UMyEquipmentSlot : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintImplementableEvent)
	void SetOccupied();
	
	UFUNCTION(BlueprintImplementableEvent)
	void SetNormal();
	
	UFUNCTION(BlueprintImplementableEvent)
	void SetDisable();

public:
	UPROPERTY(meta = (BindWidget))
	USizeBox* GridSize;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	EItemType ItemType = EItemType::Consumable;
};
