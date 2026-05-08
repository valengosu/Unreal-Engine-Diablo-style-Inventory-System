// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AvatarCaptureActor.generated.h"

class AMyEquipmentActor;
class APawn;

UCLASS()
class INVENTORY_API AAvatarCaptureActor : public AActor
{
	GENERATED_BODY()

public:
	AAvatarCaptureActor();
 
protected:
	virtual void BeginPlay() override;
 
public:
	UPROPERTY(VisibleAnywhere)
	USceneComponent* Root;

	UPROPERTY(VisibleAnywhere)
	USkeletalMeshComponent* PreviewMesh;

	UPROPERTY(VisibleAnywhere)
	USceneCaptureComponent2D* Capture;
	
	void UpdateAvatarEquipments(TArray<FPrimaryAssetId> EquippedItemAssetIds);
	
	UPROPERTY(EditDefaultsOnly, Category="MyAvatar")
	UTextureRenderTarget2D* TemplateRenderTarget;
	
	UPROPERTY(EditDefaultsOnly, Category="MyAvatar")
	UMaterialInterface* BaseMaterial;
	
	UPROPERTY()
	UTextureRenderTarget2D* RuntimeRT;
	
	UPROPERTY()
	UMaterialInstanceDynamic* RuntimeMID;
	
private:
	UPROPERTY()
	TArray<TObjectPtr<AMyEquipmentActor>> EquipmentArray;
};
