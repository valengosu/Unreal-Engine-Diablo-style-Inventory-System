 #include "MyInventoryComponent.h"
#include "MyEquipmentActor.h"
#include "MyItem.h"
#include "Net/UnrealNetwork.h"
#include "MyItemConfig.h"
#include "MyInventoryWidget.h"
#include "AvatarCaptureActor.h"
#include "GameFramework/Character.h"
#include "Kismet/GameplayStatics.h"

void FMyItemEntry::PreReplicatedRemove(const FFastArraySerializer& Serializer)
{
	const FMyItemArray& MyArray = static_cast<const FMyItemArray&>(Serializer);
	if (MyArray.MyInventoryWidget.IsValid() == true)
	{
		MyArray.MyInventoryWidget->RemoveItemWidget(InstanceId);
	}
}
	
void FMyItemEntry::PostReplicatedAdd(const FFastArraySerializer& Serializer)
{
	const FMyItemArray& MyArray = static_cast<const FMyItemArray&>(Serializer);
 	if (MyArray.MyInventoryWidget.IsValid() == true)
 	{
 		MyArray.MyInventoryWidget->AddIconWidget(InstanceId, ItemConfigId, ItemOccupiedArea);
 	}
}
	
void FMyItemEntry::PostReplicatedChange(const FFastArraySerializer& Serializer)
{
	const FMyItemArray& MyArray = static_cast<const FMyItemArray&>(Serializer);
	if (MyArray.MyInventoryWidget.IsValid() == true)
	{
		MyArray.MyInventoryWidget->DragIconWidget(InstanceId, ItemOccupiedArea);
	}
}

UMyInventoryComponent::UMyInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
	
	Grids.SetNum(SizeY);	
	for (auto &Row : Grids)
	{
		Row.Init(UnOccupied, SizeX);
	}
	
	EquipmentArray.Init(UnOccupied, (int)EItemType::Cloak + 1);
	EquippedItemAssetIds.Init(FPrimaryAssetId(), (int)EItemType::Cloak + 1);
 	EquippedActors.Init(nullptr, (int)EItemType::Cloak + 1);
 	
	ItemArray.MyInventoryComponent = this;
}

void UMyInventoryComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME_CONDITION(UMyInventoryComponent, ItemArray, COND_OwnerOnly);
	DOREPLIFETIME(UMyInventoryComponent, EquippedItemAssetIds);
}

void UMyInventoryComponent::SetGridsState(const int State, const TArray<FInventoryGrid> &Area)
{
	for (auto &Pos : Area)
	{
		Grids[Pos.X][Pos.Y] = State;
	}
}

bool UMyInventoryComponent::IsCanPlace(const TArray<FInventoryGrid>& Area)
{
	for (auto &Pos : Area)
	{
		if (Grids[Pos.X][Pos.Y] == Occupied)
			return false;
	}
	return true;
}

void UMyInventoryComponent::AttachFMyItemEntry(const FMyItemEntry& Item)
{
	EItemType IconType = Item.MyItemConfig->IconType;
	if (IconType < EItemType::Consumable && Item.ItemOccupiedArea.IsEmpty() == true)
	{
		EquipmentArray[(int)IconType] = Occupied;
	}
	SetGridsState(Occupied, Item.ItemOccupiedArea);
}

void UMyInventoryComponent::DetachFMyItemEntry(const FMyItemEntry& Item)
{
	EItemType IconType = Item.MyItemConfig->IconType;
	if (IconType < EItemType::Consumable && Item.ItemOccupiedArea.IsEmpty() == true)
	{
		EquipmentArray[(int)IconType] = UnOccupied;
	}
	SetGridsState(UnOccupied, Item.ItemOccupiedArea);
}

int UniqueId = 0;
void UMyInventoryComponent::ServerPickupItem_Implementation(AMyItem* Item, const TArray<FInventoryGrid> &Result)  
{
	if (IsCanPlace(Result) == false)
		return;
	
	const FPrimaryAssetId PrimaryId = Item->MyItemConfig->GetPrimaryAssetId();
	UE_LOG(LogTemp, Warning, TEXT("ItemConfig PrimaryAssetId = %s"), *PrimaryId.ToString());
	//注意，需要检测配置文件上的格子布局和传递过来的格子布局是否一致，Demo省略这个校验！
	
	FMyItemEntry& NewItemEntry = ItemArray.MyItemEntryArray.AddDefaulted_GetRef();
	NewItemEntry.ItemConfigId = Item->MyItemConfig->GetPrimaryAssetId();
	NewItemEntry.MyItemConfig = Item->MyItemConfig;
	NewItemEntry.ItemOccupiedArea = Result;
	NewItemEntry.InstanceId = UniqueId++;
	ItemArray.MarkItemDirty(ItemArray.MyItemEntryArray.Last());
	
	AttachFMyItemEntry(NewItemEntry);
}

void UMyInventoryComponent::ServerDropOffItem_Implementation(int InstanceId)
{
	int32 Index = ItemArray.MyItemEntryArray.IndexOfByPredicate(
	[&](const FMyItemEntry& E)
	{
		return E.InstanceId == InstanceId;
	});
	check(Index != INDEX_NONE);
	
	FMyItemEntry &Entry = ItemArray.MyItemEntryArray[Index];
	
	if (Entry.MyItemConfig->IconType < EItemType::Consumable && Entry.ItemOccupiedArea.IsEmpty() == true)
	{
		int Pos = (int)Entry.MyItemConfig->IconType;
		EquippedItemAssetIds[Pos] = FPrimaryAssetId();
	}
	
	DetachFMyItemEntry(Entry);
	ItemArray.MyItemEntryArray.RemoveAt(Index);
	ItemArray.MarkArrayDirty();
}

void UMyInventoryComponent::OnRep_Equipped()
{
	for (int i = 0; i < EquippedActors.Num(); i++)
	{
		if (EquippedActors[i] != nullptr)
		{
			EquippedActors[i]->Destroy();
			EquippedActors[i] = nullptr;
		}
	}
	
	for (int i = 0; i < EquippedItemAssetIds.Num(); i++)
	{
		if (EquippedItemAssetIds[i].IsValid() == true)
		{
			AMyEquipmentActor* EquipmentActor = GetWorld()->SpawnActor<AMyEquipmentActor>();
			EquipmentActor->AssetId = EquippedItemAssetIds[i];
			EquipmentActor->EquipOnSkeletalMeshComponent(Cast<ACharacter>(GetOwner())->GetMesh());
			EquippedActors[i] = EquipmentActor;
		}
	}
	
	if (Cast<APawn>(GetOwner())->IsLocallyControlled())
	{
		TArray<AActor*> Result;
		UGameplayStatics::GetAllActorsWithTag(GetWorld(), TEXT("AvatarCaptureActor"), Result);
		AAvatarCaptureActor *AvatarCaptureActor = Cast<AAvatarCaptureActor>(Result[0]);
		AvatarCaptureActor->UpdateAvatarEquipments(EquippedItemAssetIds);	
	}
}

void UMyInventoryComponent::ServerDragItem_Implementation(int InstanceId, const TArray<FInventoryGrid>& Result)
{
	int32 Index = ItemArray.MyItemEntryArray.IndexOfByPredicate(
	[&](const FMyItemEntry& E)
	{
		return E.InstanceId == InstanceId;
	});
	check(Index != INDEX_NONE);
	
	FMyItemEntry& Entry = ItemArray.MyItemEntryArray[Index];
	
	if (Entry.MyItemConfig->IconType < EItemType::Consumable)
	{
		int Pos = (int)Entry.MyItemConfig->IconType;
		
		//Drag from Bag to Equipment slot
		if (Entry.ItemOccupiedArea.IsEmpty() == false && Result.IsEmpty() == true)
		{
			EquippedItemAssetIds[Pos] = Entry.MyItemConfig->GetPrimaryAssetId();
		}
		
		//Drag from Equipment slot to Bag
		if (Entry.ItemOccupiedArea.IsEmpty() == true && Result.IsEmpty() == false)
		{
			EquippedItemAssetIds[Pos] = FPrimaryAssetId();
		}
	}
		
	DetachFMyItemEntry(Entry);
	Entry.ItemOccupiedArea = Result;
	AttachFMyItemEntry(Entry);
	
	ItemArray.MarkItemDirty(Entry);
}

void UMyInventoryComponent::BeginPlay()
{
	Super::BeginPlay();
}

bool UMyInventoryComponent::TryGetSpace(FIntPoint Size, TArray<FInventoryGrid> &Result)
{
	Result.Empty();
	for (int i = 0; i < Grids.Num(); i++)
	{
		for (int j = 0; j < Grids[i].Num(); j++)
		{
			if (GetItemArea(FIntPoint(i, j), Size, Result) == true)
				return true;
		}
	}
	return false;
}

bool UMyInventoryComponent::GetItemArea(FIntPoint StartGrid, FIntPoint Size, TArray<FInventoryGrid> &Result)
{
	Result.Empty();
	bool IsFound = true;
	
	for (int x = 0; x < Size.X; x++)
	{
		for (int y = 0; y < Size.Y; y++) 
		{		
			FInventoryGrid P(StartGrid.X, StartGrid.Y);
			P.X += y;
			P.Y += x;
			
			if (P.X >= Grids.Num() || P.Y >= Grids[0].Num())
			{
				IsFound = false;
				continue;
			}
			
			if (Grids[P.X][P.Y] != UMyInventoryComponent::UnOccupied)
			{
				IsFound = false;
			}
			
			Result.Add(P);
		}
	}
	return IsFound;
}


// Called every frame
void UMyInventoryComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                          FActorComponentTickFunction* ThisTickFunction)
{
	/*const ENetMode NetMode = GetOwner()->GetNetMode();
	const TCHAR* ModeStr =
		(NetMode == NM_Client) ? TEXT("CLIENT") :
		(NetMode == NM_ListenServer) ? TEXT("LISTEN_SERVER") :
		(NetMode == NM_DedicatedServer) ? TEXT("DEDICATED_SERVER") :
		TEXT("STANDALONE");

	UE_LOG(LogTemp, Warning, TEXT("[%s] Owner=%s LocalRole=%d RemoteRole=%d HasAuthority=%d"),
		ModeStr,
		*GetNameSafe(GetOwner()),
		(int)GetOwner()->GetLocalRole(),
		(int)GetOwner()->GetRemoteRole(),
		GetOwner()->HasAuthority());*/
}

