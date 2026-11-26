// Copyright Jason Mao


#include "Characters/GP_EnemyCharacter.h"

#include "AbilitySystem/GP_AbilitySystemComponent.h"
#include "AbilitySystem/GP_AttributeSet.h"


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

// Called when the game starts or when spawned
void AGP_EnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	if (!IsValid(m_abilitySystemComponent)) return;
	m_abilitySystemComponent->InitAbilityActorInfo(this, this);
	
	if (!HasAuthority()) return;
	
	GiveStartUpAbilities();
	InitializeAttributes();
}
