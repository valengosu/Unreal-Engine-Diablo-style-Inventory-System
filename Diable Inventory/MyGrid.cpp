// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGrid.h"

bool UMyGrid::IsOccupied() const
{
	bool bOccupied = false;
	UMyInventoryComponent* InventoryComponent = MyInventoryComponent.Get();
	if (InventoryComponent != nullptr)
	{
		bOccupied = InventoryComponent->Grids[GridPos.X][GridPos.Y] == UMyInventoryComponent::Occupied;
	}
	UE_LOG(LogTemp, Log, TEXT("UMyGrid::IsOccupied  Grid(%d, %d) = %s"), GridPos.X, GridPos.Y, bOccupied ? TEXT("TRUE") : TEXT("FALSE"));
	return bOccupied; 
}

void UMyGrid::SetTexture(UTexture2D* InTexture)
{
	FSlateBrush Brush;
	Brush.SetResourceObject(InTexture);
	BackGround->SetBrush(Brush);
}
