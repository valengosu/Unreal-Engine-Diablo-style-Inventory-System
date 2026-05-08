// Fill out your copyright notice in the Description page of Project Settings.
#include "MyInventoryWidget.h"
#include "MyPlayerController.h"
#include "Components/Button.h"
#include "MyGrid.h"
#include "Components/WrapBox.h"
#include "Components/WrapBoxSlot.h"
#include "MyItemConfig.h"
#include "MyInventoryComponent.h"
#include "MyIconWidget.h"
#include "Blueprint/DragDropOperation.h"
#include "Components/CanvasPanel.h"
#include "MyEquipmentSlot.h"
#include "Components/Image.h"
#include "Components/CanvasPanelSlot.h"

FTimerHandle BindTimer;
void UMyInventoryWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	BtnClose->OnClicked.AddDynamic(this, &UMyInventoryWidget::BtnCloseClicked);
	GetWorld()->GetTimerManager().SetTimer(BindTimer, this, &UMyInventoryWidget::TryBindInventory, 0.1f, true);
}

void UMyInventoryWidget::TryBindInventory()
{
	auto *Pawn = GetOwningPlayerPawn();
	if (Pawn == nullptr)
		return;
	
	MyInventoryComponent = Pawn->FindComponentByClass<UMyInventoryComponent>();
	if (MyInventoryComponent == nullptr)
		return;
	
	MyInventoryComponent->ItemArray.MyInventoryWidget = this;
	
	for (int i = 0; i < MyInventoryComponent->SizeY; i++)
	{
		TArray<TObjectPtr<UMyGrid>> GridArray;
		for (int j = 0; j < MyInventoryComponent->SizeX; j++)
		{
			UMyGrid* Grid = CreateWidget<UMyGrid>(this, MyGridClass);
			Grid->GridSize->SetWidthOverride(42.f);
			Grid->GridSize->SetHeightOverride(42.f);
			Grid->GridPos = FInventoryGrid(i, j);
			Grid->MyInventoryComponent = MyInventoryComponent;
			GridArray.Add(Grid);
			
			UWrapBoxSlot* WrapSlot = GridWrapBox->AddChildToWrapBox(Grid);
			WrapSlot->SetPadding(FMargin(0.0f));
		} 
		UMyGrids.Add(GridArray);
	}
	UMyIconWidget::DeltaLength = 42.f * 0.3f;
	
	EquipmentSlots.Add(WeaponSlot);
	EquipmentSlots.Add(CloakSlot);
	for (int i = (int)EItemType::Weapon; i <= (int)EItemType::Cloak; i++)
	{
		EquipmentSlots[i]->ItemType = (EItemType)(i);
		EquipmentSlots[i]->SetNormal();
	}
	
	GetWorld()->GetTimerManager().ClearTimer(BindTimer);
}

void UMyInventoryWidget::BtnCloseClicked()
{
	MyPlayerController->ShowUIMode(false);
	SetVisibility(ESlateVisibility::Collapsed);
}

void UMyInventoryWidget::GetLocalPosAndSizeFromGrids(const TArray<FInventoryGrid>& Grids, FVector2D& OutPos, FVector2D& OutSize)
{
	float MinSizeX = FLT_MAX; 
	float MaxSizeX = -FLT_MAX;
	float MinSizeY = FLT_MAX; 
	float MaxSizeY = -FLT_MAX;
	
	for (const FInventoryGrid& Grid : Grids)
	{
		UMyGrid *MyGrid = UMyGrids[Grid.X][Grid.Y]; //TODO...check！
		
		const FGeometry& Geo = MyGrid->GetCachedGeometry();
		
		FVector2D TopLeft = Geo.GetAbsolutePosition();
		FVector2D BottomRight = TopLeft + Geo.GetLocalSize();
		
		MinSizeX = FMath::Min(MinSizeX, TopLeft.X);
		MinSizeY = FMath::Min(MinSizeY, TopLeft.Y);
		MaxSizeX = FMath::Max(MaxSizeX, BottomRight.X);
		MaxSizeY = FMath::Max(MaxSizeY, BottomRight.Y);
	}
	
	OutPos.X = MinSizeX;
	OutPos.Y = MinSizeY;
	OutSize.X = MaxSizeX - MinSizeX;
	OutSize.Y = MaxSizeY - MinSizeY;
	
	const FGeometry& CanvasGeo = ScreenCanvas->GetCachedGeometry();
	OutPos = CanvasGeo.AbsoluteToLocal(OutPos);
}

void UMyInventoryWidget::RenderIconWidgets()
{
	for (auto MyIconWidget: UMyIconWidgetArray)
	{
		RenderIconWidget(MyIconWidget);
	}
}

void UMyInventoryWidget::RenderIconWidget(UMyIconWidget *MyIconWidget)
{
	MyIconWidget->SetVisibility(ESlateVisibility::Visible);
	
	if (MyIconWidget->GetParent() == nullptr)
	{
		ScreenCanvas->AddChildToCanvas(MyIconWidget);
		MyIconWidget->IconImage->SetBrushFromTexture(MyIconWidget->MyItemConfig->Icon);
	}
	
	if (MyIconWidget->IsEquipped() == true)
	{
		RenderIconWidgetOnEquipSlot(MyIconWidget);
	}
	else
	{
		RenderIconWidgetOnBag(MyIconWidget);
	}
}

void UMyInventoryWidget::RenderIconWidgetOnBag(UMyIconWidget* MyIconWidget)
{
	if (MyIconWidget->OnBagLocalSize == FVector2D::ZeroVector)
	{
		FVector2D GridSize = UMyGrids[0][0]->GetCachedGeometry().GetLocalSize();
		MyIconWidget->OnBagLocalSize = GridSize* MyIconWidget->MyItemConfig->IconSize;
	}
	
	FVector2D LocalPos;
	FVector2D Size;
	GetLocalPosAndSizeFromGrids(MyIconWidget->ItemOccupiedArea, LocalPos, Size);
	MyIconWidget->IconSizeBox->SetWidthOverride(MyIconWidget->OnBagLocalSize.X);
	MyIconWidget->IconSizeBox->SetHeightOverride(MyIconWidget->OnBagLocalSize.Y);
	Cast<UCanvasPanelSlot>(MyIconWidget->Slot)->SetSize(FVector2D(MyIconWidget->OnBagLocalSize.X, MyIconWidget->OnBagLocalSize.Y));
	Cast<UCanvasPanelSlot>(MyIconWidget->Slot)->SetPosition(LocalPos);
	
	for (const auto Pos : MyIconWidget->ItemOccupiedArea)
	{
		UMyGrids[Pos.X][Pos.Y]->SetOccupied();
	}
}

void UMyInventoryWidget::RenderIconWidgetOnEquipSlot(UMyIconWidget* MyIconWidget)
{
	if (MyIconWidget->IsEquipped() == false)
		return;
	
	EItemType ItemType = MyIconWidget->MyItemConfig->IconType;
	const FGeometry& Geo = EquipmentSlots[(int)ItemType]->GetCachedGeometry();
	
	MyIconWidget->IconSizeBox->SetWidthOverride(Geo.GetLocalSize().X);
	MyIconWidget->IconSizeBox->SetHeightOverride(Geo.GetLocalSize().Y);
	Cast<UCanvasPanelSlot>(MyIconWidget->Slot)->SetSize(FVector2D(Geo.GetLocalSize().X, Geo.GetLocalSize().Y));
	
	FVector2D OutPos = ScreenCanvas->GetCachedGeometry().AbsoluteToLocal(Geo.GetAbsolutePosition());
	Cast<UCanvasPanelSlot>(MyIconWidget->Slot)->SetPosition(OutPos);
	
	EquipmentSlots[(int)ItemType]->SetOccupied();
}

void UMyInventoryWidget::AddIconWidget(int InstanceId, FPrimaryAssetId ItemConfigId,const TArray<FInventoryGrid> &ItemOccupiedArea)
{
	UMyItemConfig* MyItemConfig = MyPlayerController->GetMyItemConfig(ItemConfigId);
	check(MyItemConfig);
	
	UMyIconWidget* IconWidget = CreateWidget<UMyIconWidget>(this, UMyIconWidgetClass);
	IconWidget->MyItemConfig = MyItemConfig;
	IconWidget->ItemOccupiedArea = ItemOccupiedArea;
	IconWidget->MyInventoryWidget = this;
	IconWidget->InstanceId = InstanceId;
	
	UMyIconWidgetArray.Add(IconWidget);
	AttachIconWidget(IconWidget);
	
	if (GetVisibility() == ESlateVisibility::Visible)
	{
		isRenderIconWidget = true;
	}
}

void UMyInventoryWidget::GetOverlapGrids(const FGeometry& IconGeo, TArray<FInventoryGrid> &OccupiedArea)
{
	OccupiedArea.Empty();
	for (int i = 0; i < UMyGrids.Num(); i++)
	{
		for (int j = 0; j < UMyGrids[i].Num(); j++)
		{
			UMyGrid* MyGrid = UMyGrids[i][j]; 
			FVector2D AbsPos = MyGrid->GetCachedGeometry().GetAbsolutePosition();
			FVector2D LocalSize = MyGrid->GetCachedGeometry().GetLocalSize();
			FVector2D CenterPos = AbsPos + 0.5 * LocalSize;
			
			if (IconGeo.IsUnderLocation(CenterPos) == true)
			{
				OccupiedArea.Add(FInventoryGrid(i, j));
			}
		}
	}
}

void UMyInventoryWidget::SetOverlapGridsState(const TArray<FInventoryGrid> &OverlapArea)
{
	for (const auto Pos : OverlapArea)
	{
		int State = MyInventoryComponent->Grids[Pos.X][Pos.Y];
		if (State == UMyInventoryComponent::Occupied)
		{
			UMyGrids[Pos.X][Pos.Y]->SetDisable();
		}
		if (State == UMyInventoryComponent::UnOccupied)
		{
			UMyGrids[Pos.X][Pos.Y]->SetOccupied();
		}
	}	
}

void UMyInventoryWidget::ClearOverlapGridsState(const TArray<FInventoryGrid> &OverlapArea)
{
	for (const auto Pos : OverlapArea)
	{
		int State = MyInventoryComponent->Grids[Pos.X][Pos.Y];
		if (State == UMyInventoryComponent::Occupied)
		{
			UMyGrids[Pos.X][Pos.Y]->SetOccupied();
		}
		if (State == UMyInventoryComponent::UnOccupied)
		{
			UMyGrids[Pos.X][Pos.Y]->SetNormal();
		}
	}
}

void UMyInventoryWidget::ClearEquipmentSlotsState()
{
	for (int i = 0; i < EquipmentSlots.Num(); i++)
	{
		int State = MyInventoryComponent->EquipmentArray[i];
		if (State == UMyInventoryComponent::Occupied)
		{
			EquipmentSlots[i]->SetOccupied();
		}
		if (State == UMyInventoryComponent::UnOccupied)
		{
			//UE_LOG(LogTemp, Warning, TEXT("normal"));
			EquipmentSlots[i]->SetNormal();
		}
	}
}

void UMyInventoryWidget::SetEquipmentSlotsState(const UMyIconWidget *VisualIconWidget)
{
	for (int i = 0; i < EquipmentSlots.Num(); i++)
	{
		if (IsWidgetsIntersect(VisualIconWidget, EquipmentSlots[i]) == true)
		{
			if ((int)VisualIconWidget->MyItemConfig->IconType == i && 
				MyInventoryComponent->EquipmentArray[i] == UMyInventoryComponent::UnOccupied)
			{
				EquipmentSlots[i]->SetOccupied();
				return;
			}
			EquipmentSlots[i]->SetDisable();
			return;
		}
	}
}

void UMyInventoryWidget::DetachIconWidget(UMyIconWidget* IconWidget)
{
	if (IconWidget->IsEquipped() == true)
	{
		EItemType ItemType = IconWidget->MyItemConfig->IconType;
		MyInventoryComponent->EquipmentArray[(int)ItemType] = UMyInventoryComponent::UnOccupied; 
	}
	MyInventoryComponent->SetGridsState(UMyInventoryComponent::UnOccupied, IconWidget->ItemOccupiedArea);
}

void UMyInventoryWidget::AttachIconWidget(UMyIconWidget* IconWidget)
{
	if (IconWidget->IsEquipped() == true)
	{
		EItemType ItemType = IconWidget->MyItemConfig->IconType;
		MyInventoryComponent->EquipmentArray[(int)ItemType] = UMyInventoryComponent::Occupied; 
	}
	MyInventoryComponent->SetGridsState(UMyInventoryComponent::Occupied, IconWidget->ItemOccupiedArea);
}

bool UMyInventoryWidget::IsWidgetsIntersect(const UWidget* WidgetA, const UWidget* WidgetB)
{
	FSlateRect RectA = WidgetA->GetCachedGeometry().GetLayoutBoundingRect();
	FSlateRect RectB = WidgetB->GetCachedGeometry().GetLayoutBoundingRect();
	return FSlateRect::DoRectanglesIntersect(RectA, RectB);
}

UMyIconWidget* UMyInventoryWidget::GetIconWidget(int InstanceId)
{
	for (int i = 0; i < UMyIconWidgetArray.Num(); i++)
	{
		if (UMyIconWidgetArray[i]->InstanceId == InstanceId)
			return UMyIconWidgetArray[i];
	}
	return nullptr;
}

void UMyInventoryWidget::RemoveItemWidget(int InstanceId)
{
	UMyIconWidget* MyIconWidget = GetIconWidget(InstanceId);
	check(MyIconWidget);
	
	DetachIconWidget(MyIconWidget);
	MyIconWidget->RemoveFromParent();
	UMyIconWidgetArray.Remove(MyIconWidget);
}

void UMyInventoryWidget::DragIconWidget(int InstanceId, const TArray<FInventoryGrid>& ItemOccupiedArea)
{
	UMyIconWidget* MyIconWidget = GetIconWidget(InstanceId);
	check(MyIconWidget);
	
	DetachIconWidget(MyIconWidget);
	MyIconWidget->ItemOccupiedArea = ItemOccupiedArea;
	AttachIconWidget(MyIconWidget);
	
	RenderIconWidget(MyIconWidget);
}

int FrameCount = 0;
void UMyInventoryWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	
	if (isRenderIconWidget == true && FrameCount++ > 1)
	{
		RenderIconWidgets();
		isRenderIconWidget = false;
		FrameCount = 0;
	}  
}

bool UMyInventoryWidget::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	UMyIconWidget* VisualIconWidget = Cast<UMyIconWidget>(InOperation->DefaultDragVisual);
	ClearOverlapGridsState(VisualIconWidget->OverlapArea);
	ClearEquipmentSlotsState();
	
	UMyIconWidget* MyIconWidget = Cast<UMyIconWidget>(InOperation->Payload);
	
	//Outside of Bag Area	
	if (IsWidgetsIntersect(VisualIconWidget, BagArea) == false)
	{
		MyInventoryComponent->ServerDropOffItem(MyIconWidget->InstanceId);
		UE_LOG(LogTemp, Warning, TEXT("Remove Item %d!!"), MyIconWidget->InstanceId);
		return true;
	}
	
	//Inside of Grid Area
	if (IsWidgetsIntersect(VisualIconWidget, GridWrapBox) == true)
	{
		int OccpuySize = VisualIconWidget->MyItemConfig->IconSize.X * VisualIconWidget->MyItemConfig->IconSize.Y;
		if (OccpuySize != VisualIconWidget->OverlapArea.Num())
		{	
			goto Reset;
		}
		
		if (MyInventoryComponent->IsCanPlace(VisualIconWidget->OverlapArea) == false)
		{
			goto Reset;
		}
		
		MyInventoryComponent->ServerDragItem(MyIconWidget->InstanceId, VisualIconWidget->OverlapArea);
		return true;
	}
	
	//Inside of EquipmentSlots
	for (int i = 0; i < EquipmentSlots.Num(); i++)
	{
		if (IsWidgetsIntersect(VisualIconWidget, EquipmentSlots[i]) == true)
		{
			if ((int)MyIconWidget->MyItemConfig->IconType == i &&
				MyInventoryComponent->EquipmentArray[i] == UMyInventoryComponent::UnOccupied)
			{
				MyInventoryComponent->ServerDragItem(MyIconWidget->InstanceId, VisualIconWidget->OverlapArea);
				return true;
			}
			break;
		}
	}
	
Reset:
	RenderIconWidget(MyIconWidget);
	AttachIconWidget(MyIconWidget);
	return true;
}