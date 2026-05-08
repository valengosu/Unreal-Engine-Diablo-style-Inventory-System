#include "MyIconWidget.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "MyInventoryComponent.h"
#include "Components/CanvasPanelSlot.h"
#include "MyInventoryWidget.h"
#include "MyItemConfig.h"
#include "Blueprint/DragDropOperation.h"
#include "Components/CanvasPanel.h"
#include "Components/WrapBox.h"

float UMyIconWidget::DeltaLength = 0.f;

FReply UMyIconWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (InMouseEvent.IsMouseButtonDown(EKeys::LeftMouseButton))
	{
		FReply Res = UWidgetBlueprintLibrary::DetectDragIfPressed(InMouseEvent,this, EKeys::LeftMouseButton).NativeReply;
		return Res;
	}
	return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}

void UMyIconWidget::NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent, UDragDropOperation*& OutOperation)
{
	// 这里先不用调用 Super（UMG 默认是空实现）
	// Super::NativeOnDragDetected(InGeometry, InMouseEvent, OutOperation);

	UDragDropOperation* DragOp = NewObject<UDragDropOperation>();
	DragOp->Payload = this;
	UMyIconWidget* DragVisual = CreateWidget<UMyIconWidget>(GetWorld(), GetClass());
	DragVisual->MyInventoryWidget = this->MyInventoryWidget;
	DragVisual->IconImage->SetBrush(this->IconImage->GetBrush());
	DragVisual->IconSizeBox->SetWidthOverride(OnBagLocalSize.X);
	DragVisual->IconSizeBox->SetHeightOverride(OnBagLocalSize.Y);
	DragVisual->MyItemConfig = this->MyItemConfig;
	DragVisual->LastDragPos = FVector2D(-FLT_MAX, -FLT_MAX);
	DragVisual->OverlapArea = this->ItemOccupiedArea;
	DragVisual->isVisual = true; 
	
	DragOp->DefaultDragVisual = DragVisual;
	DragOp->Pivot = EDragPivot::CenterCenter;
	OutOperation = DragOp;
	
	MyInventoryWidget->DetachIconWidget(this);
	SetVisibility(ESlateVisibility::Collapsed);
}

void UMyIconWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	if (isVisual == false)
		return;
	
	FVector2D Offset = MyGeometry.GetAbsolutePosition() - LastDragPos;
	if (FMath::Abs(Offset.X) < DeltaLength && FMath::Abs(Offset.Y) < DeltaLength)
		return;
	LastDragPos = MyGeometry.GetAbsolutePosition();
	
	MyInventoryWidget->ClearOverlapGridsState(OverlapArea);
	MyInventoryWidget->GetOverlapGrids(MyGeometry, OverlapArea);
	MyInventoryWidget->SetOverlapGridsState(OverlapArea);
	
	MyInventoryWidget->ClearEquipmentSlotsState();
	MyInventoryWidget->SetEquipmentSlotsState(this);
}

bool UMyIconWidget::IsEquipped() const
{
	if (IsEquipment() == true && ItemOccupiedArea.IsEmpty() == true)
		return true;
	return false;
}

bool UMyIconWidget::IsEquipment() const
{
	return MyItemConfig->IconType < EItemType::Consumable;
}
