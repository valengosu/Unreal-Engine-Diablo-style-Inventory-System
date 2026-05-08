#include "MyEquipmentActor.h"
#include "Net/UnrealNetwork.h"
#include "MyPlayerController.h"
#include "GameFramework/Character.h"
#include "MyItemConfig.h"

AMyEquipmentActor::AMyEquipmentActor()
{
	bReplicates = true;
	
	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
	
	StaticMeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMeshComp->SetupAttachment(Root);
	StaticMeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	StaticMeshComp->SetSimulatePhysics(false);
	StaticMeshComp->SetVisibility(true);
	
	SkeletalMeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMesh"));
	SkeletalMeshComp->SetupAttachment(Root);
	SkeletalMeshComp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SkeletalMeshComp->SetSimulatePhysics(false);
	SkeletalMeshComp->SetVisibility(true);
}

void AMyEquipmentActor::BeginPlay()
{
	Super::BeginPlay();
}

void AMyEquipmentActor::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AMyEquipmentActor, AssetId);
}

void AMyEquipmentActor::EquipOnSkeletalMeshComponent(USkeletalMeshComponent* SkeletalMeshComponent)
{
	AMyPlayerController* MyPlayerController = Cast<AMyPlayerController>(GetWorld()->GetFirstPlayerController()); 
	UMyItemConfig* MyItemConfig = MyPlayerController->GetMyItemConfig(AssetId);
	FName SocketName;
	
	if (MyItemConfig->EquipSkeletalMesh != nullptr)
	{
		SkeletalMeshComp->SetSkeletalMesh(MyItemConfig->EquipSkeletalMesh);
		SkeletalMeshComp->SetVisibility(true);
	}
	if (MyItemConfig->EquipStaticMesh != nullptr)
	{
		StaticMeshComp->SetStaticMesh(MyItemConfig->EquipStaticMesh);
		StaticMeshComp->SetVisibility(true);
		SocketName = TEXT("hand_rSocket");
	}
	
	bool bo = AttachToComponent(SkeletalMeshComponent, FAttachmentTransformRules::SnapToTargetNotIncludingScale, SocketName);
	UE_LOG(LogTemp, Warning, TEXT("Tick: %d"), bo);
}


