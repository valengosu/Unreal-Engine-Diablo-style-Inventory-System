// Fill out your copyright notice in the Description page of Project Settings.

#include "MyPlayerController.h"

#include "AvatarCaptureActor.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "MyHUDWidget.h"
#include "MyInventoryComponent.h"
#include "MyInventoryWidget.h"
#include "MyItem.h"
#include "MyItemConfig.h"
#include "Components/Image.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"

void AMyPlayerController::BeginPlay()
{
	Super::BeginPlay();
	//UE_LOG(LogTemp, Warning, TEXT("BeginPlay"));
	
	if (IsLocalController() == true)
	{
		UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()); //TODO..故意等待崩溃！实验！！
		for (auto imc : IMCs)
		{
			Subsystem->AddMappingContext(imc, 0);
		}
		
		MyHUDWidget = CreateWidget<UMyHUDWidget>(this, MyHUDWidgetClass);
		MyHUDWidget->AddToViewport();	
		
		MyInventoryWdiget = CreateWidget<UMyInventoryWidget>(this, MyInventoryWdigetClass);
		MyInventoryWdiget->AddToViewport();
		MyInventoryWdiget->SetVisibility(ESlateVisibility::Collapsed);
		
		MyInventoryWdiget->MyPlayerController = this;
	}
}

void AMyPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	
	if (HasAuthority() == false)
		return;
	
	if (InPawn->FindComponentByClass<UMyInventoryComponent>() != nullptr)
		return;
	
	UMyInventoryComponent* Inventory = NewObject<UMyInventoryComponent>(InPawn,UMyInventoryComponent::StaticClass(),TEXT("MyInventoryComponent"));
	Inventory->RegisterComponent();
	InPawn->AddInstanceComponent(Inventory); 
	Inventory->SetIsReplicated(true);
}

void AMyPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(InputComponent);
	EnhancedInputComponent->BindAction(PickUpAction, ETriggerEvent::Started, this, &AMyPlayerController::TryPickUp);
	EnhancedInputComponent->BindAction(ToggleInventoryAction, ETriggerEvent::Started, this, &AMyPlayerController::ToggleInventory);
}

void AMyPlayerController::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	//UE_LOG(LogTemp, Warning, TEXT("Tick"));
	
	//!!!! PlayerController Tick can be called before BeginPlay!！！
	if (IsLocalController() == true && MyHUDWidget != nullptr)
	{
		TraceItem();
	}
}

void AMyPlayerController::TraceItem()
{
	int32 SizeX, SizeY;
	GetViewportSize(SizeX, SizeY);
	FVector2D ScreenCenter(SizeX * 0.5f, SizeY * 0.5f);
	
	FVector start;
	FVector forward;
	auto bo = UGameplayStatics::DeprojectScreenToWorld(this, ScreenCenter, start, forward);
	if (bo == false)
		return;
	
	FHitResult HitResult;
	GetWorld()->LineTraceSingleByChannel(HitResult, start, start + forward.GetSafeNormal() * 500.0f, channel); //todo...这里查查怎么初始化
	AActor* HitItem = HitResult.GetActor();
	
	//TracedItem = nullptr;
	MyHUDWidget->ShowPickMessage(false);
	
	if (HitItem != nullptr)
	{
		MyHUDWidget->ShowPickMessage(true);
		
		if (HitItem != TracedItem)
		{
			TracedItem = HitItem;
			auto dis = FVector::Distance(GetPawn()->GetActorLocation(), TracedItem->GetActorLocation());
			UE_LOG(LogTemp, Log, TEXT("%s |  %.1f"), *TracedItem->GetFullName(), dis);	
		}
	}
}

void AMyPlayerController::ToggleInventory()
{
	auto v = MyInventoryWdiget->GetVisibility();
	if (v == ESlateVisibility::Visible)
	{
		ShowUIMode(false);
		MyInventoryWdiget->SetVisibility(ESlateVisibility::Collapsed);
	}
	else
	{
		ShowUIMode(true);
		MyInventoryWdiget->SetVisibility(ESlateVisibility::Visible);
		MyInventoryWdiget->isRenderIconWidget = true;
		
		if (MyInventoryWdiget->AvatarViewPort->Brush.GetResourceObject() == nullptr)
		{
			TArray<AActor*> Result;
			UGameplayStatics::GetAllActorsWithTag(GetWorld(), TEXT("AvatarCaptureActor"), Result);
			AAvatarCaptureActor *AvatarCaptureActor = Cast<AAvatarCaptureActor>(Result[0]);
			MyInventoryWdiget->AvatarViewPort->SetBrushFromMaterial(AvatarCaptureActor->RuntimeMID);
		}
	}
}

void AMyPlayerController::ShowUIMode(bool bo)
{
	if (bo == true)
	{
		FInputModeGameAndUI InputMode;
		SetInputMode(InputMode);
		SetShowMouseCursor(true);
	}
	
	else if (bo == false)
	{
		FInputModeGameOnly InputMode;
		SetInputMode(InputMode);
		SetShowMouseCursor(false);
	}
}

UMyItemConfig* AMyPlayerController::GetMyItemConfig(FPrimaryAssetId ItemConfigId)
{
	for (auto Config : AllItemConfigs)
	{
		if (Config->GetPrimaryAssetId() == ItemConfigId)
		{
			return Config;
		}
	}
	return nullptr;
}

void AMyPlayerController::TryPickUp()
{
	if (TracedItem == nullptr)
		return;
	
	AMyItem *MyItem = Cast<AMyItem>(TracedItem);
	
	TArray<FInventoryGrid> Result;
	bool bo = MyInventoryWdiget->MyInventoryComponent->TryGetSpace(MyItem->MyItemConfig->IconSize, Result);
	if (bo == true)
	{
		MyInventoryWdiget->MyInventoryComponent->ServerPickupItem(MyItem, Result);
	}
}


