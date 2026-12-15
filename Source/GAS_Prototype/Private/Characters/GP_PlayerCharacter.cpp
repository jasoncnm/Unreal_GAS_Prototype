// Copyright Jason Mao


#include "GAS_Prototype/Public/Characters/GP_PlayerCharacter.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystem/GP_AttributeSet.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Player/GP_PlayerState.h"

AGP_PlayerCharacter::AGP_PlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	UCharacterMovementComponent* characterMovement = GetCharacterMovement();

	characterMovement->bOrientRotationToMovement = true;
	characterMovement->RotationRate = FRotator(0.0f, 540.0f, 0.0f);
	characterMovement->JumpZVelocity = 500.0f;
	characterMovement->AirControl = 0.35f;
	characterMovement->MaxWalkSpeed = 500.0f;
	characterMovement->MinAnalogWalkSpeed = 20.f;
	characterMovement->BrakingDecelerationWalking = 2000.f;
	characterMovement->BrakingDecelerationFalling = 1500.f;

	m_cameraBoom = CreateDefaultSubobject<USpringArmComponent>("m_cameraBoom");
	m_cameraBoom->SetupAttachment(GetRootComponent());
	m_cameraBoom->TargetArmLength = 600.0f;
	m_cameraBoom->bUsePawnControlRotation = true;

	m_followCamera = CreateDefaultSubobject<UCameraComponent>("m_followCamera");
	m_followCamera->SetupAttachment(m_cameraBoom, USpringArmComponent::SocketName);
	m_followCamera->bUsePawnControlRotation = false;
	
	Tags.Add(GASTags::player);
}

void AGP_PlayerCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (!IsValid(GetAbilitySystemComponent()) || !HasAuthority()) return;

	GetAbilitySystemComponent()->InitAbilityActorInfo(GetPlayerState(), this);
	
	OnASCInitilized.Broadcast(GetAbilitySystemComponent(), GetAttributeSet());
	
	GiveStartUpAbilities();
	InitializeAttributes();
	
	UGP_AttributeSet* GP_AttributeSet = Cast<UGP_AttributeSet>(GetAttributeSet());
	if (!IsValid(GP_AttributeSet)) return;
	GetAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(GP_AttributeSet->GetHealthAttribute())
							   .AddUObject(this, &ThisClass::OnHealthChanged);

}

void AGP_PlayerCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();

	if (!IsValid(GetAbilitySystemComponent())) return;

	GetAbilitySystemComponent()->InitAbilityActorInfo(GetPlayerState(), this);
	OnASCInitilized.Broadcast(GetAbilitySystemComponent(), GetAttributeSet());
	
	UGP_AttributeSet* GP_AttributeSet = Cast<UGP_AttributeSet>(GetAttributeSet());
	if (!IsValid(GP_AttributeSet)) return;
	GetAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(GP_AttributeSet->GetHealthAttribute())
							   .AddUObject(this, &ThisClass::OnHealthChanged);

}

UAbilitySystemComponent* AGP_PlayerCharacter::GetAbilitySystemComponent() const
{
	AGP_PlayerState* playerState = Cast<AGP_PlayerState>(GetPlayerState());
	if (!IsValid(playerState)) return nullptr;

	return playerState->GetAbilitySystemComponent();
}

UAttributeSet* AGP_PlayerCharacter::GetAttributeSet() const
{
	AGP_PlayerState* playerState = Cast<AGP_PlayerState>(GetPlayerState());
	if (!IsValid(playerState)) return nullptr;

	return playerState->GetAttributeSet();
}
