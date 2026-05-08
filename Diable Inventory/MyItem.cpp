#include "MyItem.h"

AMyItem::AMyItem()
{
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	RootComponent = MeshComponent;	
	MeshComponent->SetCollisionProfileName(TEXT("Item"));
	
	SkeletalMeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMeshComp"));
	SkeletalMeshComp->SetCollisionProfileName(TEXT("Item"));
	SkeletalMeshComp->SetupAttachment(RootComponent);
	
	SetReplicates(true);
}

// Called when the game starts or when spawned
void AMyItem::BeginPlay()
{
	Super::BeginPlay();
}

