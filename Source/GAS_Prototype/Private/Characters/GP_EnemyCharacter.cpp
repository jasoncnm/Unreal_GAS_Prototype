// Copyright Jason Mao


#include "Characters/GP_EnemyCharacter.h"

#include "AbilitySystem/GP_AbilitySystemComponent.h"
#include "AbilitySystem/GP_AttributeSet.h"
#include "Runtime/AIModule/Classes/AIController.h"


// Sets default values
AGP_EnemyCharacter::AGP_EnemyCharacter()
{
	PrimaryActorTick.bCanEverTick = false;
	
	m_abilitySystemComponent = CreateDefaultSubobject<UGP_AbilitySystemComponent>("AbilitySystemComponent");
	m_abilitySystemComponent->SetIsReplicated(true);
	m_abilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);
	
	m_attributeSet = CreateDefaultSubobject<UGP_AttributeSet>("m_attributeSet");
}

UAbilitySystemComponent* AGP_EnemyCharacter::GetAbilitySystemComponent() const
{
	return m_abilitySystemComponent;
}

UAttributeSet* AGP_EnemyCharacter::GetAttributeSet() const
{
	return m_attributeSet;
}

void AGP_EnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	if (!IsValid(m_abilitySystemComponent)) return;
	m_abilitySystemComponent->InitAbilityActorInfo(this, this);
	OnASCInitilized.Broadcast(GetAbilitySystemComponent(), GetAttributeSet());
	
	if (!HasAuthority()) return;
	
	GiveStartUpAbilities();
	InitializeAttributes();
	
	UGP_AttributeSet* GP_AttributeSet = Cast<UGP_AttributeSet>(GetAttributeSet());
	if (!IsValid(GP_AttributeSet)) return;
	GetAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(GP_AttributeSet->GetHealthAttribute())
	                           .AddUObject(this, &ThisClass::OnHealthChanged);
	
}

void AGP_EnemyCharacter::HandleDeath()
{
	Super::HandleDeath();
	
	AAIController * aiController = GetController<AAIController>();
	if (!IsValid(aiController)) return;
	aiController->StopMovement();
	
}
