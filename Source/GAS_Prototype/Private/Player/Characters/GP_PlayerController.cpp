// Copyright Jason Mao


#include "Player/Characters/GP_PlayerController.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "GameFramework/Character.h"

void AGP_PlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputLocalPlayerSubsystem* inputSubSystem =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
	if (!IsValid(inputSubSystem)) return;
	for (UInputMappingContext* context : m_inputMappingContexts)
	{
		inputSubSystem->AddMappingContext(context, 0);
	}

	UEnhancedInputComponent* enhanceInputComponent = Cast<UEnhancedInputComponent>(InputComponent);
	if (!IsValid(enhanceInputComponent)) return;

	// Setup Movement Input Actions
	enhanceInputComponent->BindAction(m_jumpAction, ETriggerEvent::Started, this, &AGP_PlayerController::Jump);
	enhanceInputComponent->BindAction(m_jumpAction, ETriggerEvent::Completed, this, &AGP_PlayerController::StopJumping);
	enhanceInputComponent->BindAction(m_moveAction, ETriggerEvent::Triggered, this, &AGP_PlayerController::Move);
	enhanceInputComponent->BindAction(m_lookAction, ETriggerEvent::Triggered, this, &AGP_PlayerController::Look);

	// Setup Ability Input Actions
	enhanceInputComponent->BindAction(m_primaryAction, ETriggerEvent::Started, this, &AGP_PlayerController::Primary);
}

void AGP_PlayerController::Primary()
{
	// GEngine->AddOnScreenDebugMessage(-1, 1.0f, FColor::Green, TEXT("Hello"));
}


void AGP_PlayerController::Jump()
{
	if (!IsValid(GetCharacter())) return;
	GetCharacter()->Jump();
}

void AGP_PlayerController::StopJumping()
{
	if (!IsValid(GetCharacter())) return;
	GetCharacter()->StopJumping();
}

void AGP_PlayerController::Move(const FInputActionValue& value)
{
	if (!IsValid(GetPawn())) return;

	const FVector2D movementVector = value.Get<FVector2D>();

	// Find forward direction
	const FRotator yawRotation(0.f, GetControlRotation().Yaw, 0.f);
	const FVector forwardDirection = FRotationMatrix(yawRotation).GetUnitAxis(EAxis::X);
	const FVector rightDirection = FRotationMatrix(yawRotation).GetUnitAxis(EAxis::Y);

	GetPawn()->AddMovementInput(forwardDirection, movementVector.Y);
	GetPawn()->AddMovementInput(rightDirection, movementVector.X);
}

void AGP_PlayerController::Look(const FInputActionValue& value)
{
	const FVector2D lookAxisVector = value.Get<FVector2D>();
	AddYawInput(lookAxisVector.X);
	AddPitchInput(lookAxisVector.Y);
}
