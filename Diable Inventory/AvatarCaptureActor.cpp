#include "AvatarCaptureActor.h"
#include "Components/SceneCaptureComponent2D.h"
#include "MyEquipmentActor.h"
#include "Engine/TextureRenderTarget2D.h"
#include "MyItemConfig.h"

AAvatarCaptureActor::AAvatarCaptureActor()
{
	SetReplicates(false);
	Tags.Add(FName(TEXT("AvatarCaptureActor")));
	
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
	
	PreviewMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("PreviewMesh"));
	PreviewMesh->SetupAttachment(RootComponent);
	PreviewMesh->CastShadow = false;
	PreviewMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
	Capture = CreateDefaultSubobject<USceneCaptureComponent2D>(TEXT("Capture"));
	Capture->SetupAttachment(Root);
	
	EquipmentArray.Init(nullptr, (int)EItemType::Cloak + 1);
}

void AAvatarCaptureActor::BeginPlay()
{
	Super::BeginPlay();
	
	RuntimeRT = DuplicateObject<UTextureRenderTarget2D>(TemplateRenderTarget,this);
	Capture->TextureTarget = RuntimeRT;
	
	RuntimeMID = UMaterialInstanceDynamic::Create(BaseMaterial,this);
	RuntimeMID->SetTextureParameterValue(TEXT("AvatarTexture"), RuntimeRT);
} 

void AAvatarCaptureActor::UpdateAvatarEquipments(TArray<FPrimaryAssetId> EquippedItemAssetIds)
{
	for (int i = 0; i < EquipmentArray.Num(); i++)
	{
		if (EquipmentArray[i] != nullptr)
		{
			EquipmentArray[i]->Destroy();
			EquipmentArray[i] = nullptr;
		}
	}
	
	for (int i = 0; i < EquippedItemAssetIds.Num(); i++)
	{
		if (EquippedItemAssetIds[i].IsValid() == true)
		{
			AMyEquipmentActor* EquipmentActor = GetWorld()->SpawnActor<AMyEquipmentActor>();
			EquipmentActor->AssetId = EquippedItemAssetIds[i];
			EquipmentActor->EquipOnSkeletalMeshComponent(PreviewMesh);
			
			EquipmentArray[i] = EquipmentActor;
		}
	}
}
