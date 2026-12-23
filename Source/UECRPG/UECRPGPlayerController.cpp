// Copyright Epic Games, Inc. All Rights Reserved.

#include "UECRPGPlayerController.h"
#include "GameFramework/Pawn.h"
#include "Blueprint/AIBlueprintHelperLibrary.h"
#include "NiagaraSystem.h"
#include "NiagaraFunctionLibrary.h"
#include "UECRPGCharacter.h"
#include "Engine/World.h"
#include "EnhancedInputComponent.h"
#include "Navigation/PathFollowingComponent.h"
#include "InputActionValue.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "UECRPG.h"
#include "Camera/CameraPawn.h"
#include "Character/CharacterBase.h"
#include "Function/GlobalFunc.h"
#include "SubState/SubStateBase.h"
#include "SubSystem/UISystem.h"
#include "UI/Character/CharacterUI.h"
#include "UI/Inventory/InventoryUI.h"

AUECRPGPlayerController::AUECRPGPlayerController()
{
	bIsTouch = false;
	bMoveToMouseCursor = false;

	// create the path following comp
	PathFollowingComponent = CreateDefaultSubobject<UPathFollowingComponent>(TEXT("Path Following Component"));

	// configure the controller
	bShowMouseCursor = true;
	DefaultMouseCursor = EMouseCursor::Default;
	CachedDestination = FVector::ZeroVector;
	FollowTime = 0.f;
}

void AUECRPGPlayerController::SetupInputComponent()
{
	// set up gameplay key bindings
	Super::SetupInputComponent();

	// Only set up input on local player controllers
	if (IsLocalPlayerController())
	{
		// Add Input Mapping Context
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<
			UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}

		// Set up action bindings
		if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
		{
			// Setup mouse input events
			EnhancedInputComponent->BindAction(SetDestinationClickAction, ETriggerEvent::Started, this,
			                                   &AUECRPGPlayerController::OnInputStarted);
			EnhancedInputComponent->BindAction(SetDestinationClickAction, ETriggerEvent::Triggered, this,
			                                   &AUECRPGPlayerController::OnSetDestinationTriggered);
			EnhancedInputComponent->BindAction(SetDestinationClickAction, ETriggerEvent::Completed, this,
			                                   &AUECRPGPlayerController::OnSetDestinationReleased);
			EnhancedInputComponent->BindAction(SetDestinationClickAction, ETriggerEvent::Canceled, this,
			                                   &AUECRPGPlayerController::OnSetDestinationReleased);

			// Setup touch input events
			EnhancedInputComponent->BindAction(SetDestinationTouchAction, ETriggerEvent::Started, this,
			                                   &AUECRPGPlayerController::OnInputStarted);
			EnhancedInputComponent->BindAction(SetDestinationTouchAction, ETriggerEvent::Triggered, this,
			                                   &AUECRPGPlayerController::OnTouchTriggered);
			EnhancedInputComponent->BindAction(SetDestinationTouchAction, ETriggerEvent::Completed, this,
			                                   &AUECRPGPlayerController::OnTouchReleased);
			EnhancedInputComponent->BindAction(SetDestinationTouchAction, ETriggerEvent::Canceled, this,
			                                   &AUECRPGPlayerController::OnTouchReleased);

			EnhancedInputComponent->BindAction(ToggleInventoryUIAction, ETriggerEvent::Started, this,
			                                   &AUECRPGPlayerController::OnInventoryUIToggled);
			EnhancedInputComponent->BindAction(ToggleCharacterUIAction, ETriggerEvent::Started, this,
			                                   &AUECRPGPlayerController::OnCharacterUIToggled);

			EnhancedInputComponent->BindAction(CameraRotateAction, ETriggerEvent::Triggered, this,
			                                   &AUECRPGPlayerController::OnCameraRotate);
			EnhancedInputComponent->BindAction(CameraMoveRightAction, ETriggerEvent::Triggered, this,
			                                   &AUECRPGPlayerController::OnCameraMoveRight);
			EnhancedInputComponent->BindAction(CameraMoveForwardAction, ETriggerEvent::Triggered, this,
			                                   &AUECRPGPlayerController::OnCameraMoveForward);
			EnhancedInputComponent->BindAction(CameraZoomAction, ETriggerEvent::Triggered, this,
			                                   &AUECRPGPlayerController::OnCameraZoom);
			EnhancedInputComponent->BindAction(CameraResetAction, ETriggerEvent::Started, this,
			                                   &AUECRPGPlayerController::OnCameraReset);
		}
		else
		{
			UE_LOG(LogUECRPG, Error,
			       TEXT(
				       "'%s' Failed to find an Enhanced Input Component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."
			       ), *GetNameSafe(this));
		}
	}
}

void AUECRPGPlayerController::OnInputStarted()
{
	CurCharacter->GetController()->StopMovement();

	// Update the move destination to wherever the cursor is pointing at
	UpdateCachedDestination();

	GameState->GetSubState()->MouseBeginClickAction();
}

void AUECRPGPlayerController::OnSetDestinationTriggered()
{
	if (GameState->GetSubState()->IsTriggeringDetect())
	{
		// We flag that the input is being pressed
		FollowTime += GetWorld()->GetDeltaSeconds();

		// Update the move destination to wherever the cursor is pointing at
		UpdateCachedDestination();

		GameState->GetSubState()->MouseTriggeringAction();
	}
}

void AUECRPGPlayerController::OnSetDestinationReleased()
{
	GameState->GetSubState()->MouseEndClickAction();
}

// Triggered every frame when the input is held down
void AUECRPGPlayerController::OnTouchTriggered()
{
	bIsTouch = true;
	OnSetDestinationTriggered();
}

void AUECRPGPlayerController::OnTouchReleased()
{
	bIsTouch = false;
	OnSetDestinationReleased();
}

void AUECRPGPlayerController::OnInventoryUIToggled()
{
	UGlobalFunc::GetSubsystem<UUISystem>()->ToggleUI<UInventoryUI>();
}

void AUECRPGPlayerController::OnCharacterUIToggled()
{
	UGlobalFunc::GetSubsystem<UUISystem>()->ToggleUI<UCharacterUI>();
}

void AUECRPGPlayerController::UpdateCachedDestination()
{
	// We look for the location in the world where the player has pressed the input
	FHitResult Hit;
	bool bHitSuccessful = false;
	if (bIsTouch)
	{
		bHitSuccessful = GetHitResultUnderFinger(ETouchIndex::Touch1, ECollisionChannel::ECC_Visibility, true, Hit);
	}
	else
	{
		bHitSuccessful = GetHitResultUnderCursor(ECollisionChannel::ECC_Visibility, true, Hit);
	}

	// If we hit a surface, cache the location
	if (bHitSuccessful)
	{
		CachedDestination = Hit.Location;
	}
}

void AUECRPGPlayerController::OnCameraRotate(const FInputActionInstance& Instance)
{
	CameraPawn->Rotate(Instance.GetValue().Get<float>());
}

void AUECRPGPlayerController::OnCameraMoveRight(const FInputActionInstance& Instance)
{
	if (CameraPawn->bIsFollowingActor)
	{
		CameraPawn->StopFollowingActor();
	}
	CameraPawn->MoveRight(Instance.GetValue().Get<float>());
}

void AUECRPGPlayerController::OnCameraMoveForward(const FInputActionInstance& Instance)
{
	if (CameraPawn->bIsFollowingActor)
	{
		CameraPawn->StopFollowingActor();
	}
	CameraPawn->MoveForward(Instance.GetValue().Get<float>());
}

void AUECRPGPlayerController::OnCameraZoom(const FInputActionInstance& Instance)
{
	CameraPawn->Zoom(Instance.GetValue().Get<float>());
}

void AUECRPGPlayerController::OnCameraReset()
{
	CameraPawn->ResetAll();
	if (IsValid(CameraPawn))
	{
		CameraPawn->StartFollowingActor(CurCharacter);
	}
}

void AUECRPGPlayerController::BeginPlay()
{
	Super::BeginPlay();

	GameState = UGlobalFunc::GetGameState();

	CameraPawn = GetPawn<ACameraPawn>();
	if (IsValid(CameraPawn))
	{
		CameraPawn->Initialize();
		if (IsValid(CameraPawn))
		{
			CameraPawn->StartFollowingActor(CurCharacter);
		}
	}
}

void AUECRPGPlayerController::DoInputMove()
{
	// Move towards mouse pointer or touch
	APawn* ControlledPawn = CurCharacter;
	if (ControlledPawn != nullptr)
	{
		FVector WorldDirection = (CachedDestination - ControlledPawn->GetActorLocation()).GetSafeNormal();
		ControlledPawn->AddMovementInput(WorldDirection, 1.0, false);
	}
}

void AUECRPGPlayerController::DoSimpleMove()
{
	// If it was a short press
	if (FollowTime <= ShortPressThreshold)
	{
		// We move there and spawn some particles
		UAIBlueprintHelperLibrary::SimpleMoveToLocation(CurCharacter->GetController(), CachedDestination);
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, FXCursor, CachedDestination, FRotator::ZeroRotator,
		                                               FVector(1.f, 1.f, 1.f), true, true, ENCPoolMethod::None, true);
	}

	FollowTime = 0.f;
}

void AUECRPGPlayerController::SetCurCharacter(ACharacterBase* InCharacter)
{
	if (IsValid(InCharacter))
	{
		CurCharacter = InCharacter;

		if (IsValid(CameraPawn))
		{
			CameraPawn->StartFollowingActor(CurCharacter);
		}
	}
}
