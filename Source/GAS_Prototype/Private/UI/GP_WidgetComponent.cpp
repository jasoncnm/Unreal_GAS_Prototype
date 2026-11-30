// Copyright Jason Mao


#include "UI/GP_WidgetComponent.h"

#include "AbilitySystem/GP_AbilitySystemComponent.h"
#include "AbilitySystem/GP_AttributeSet.h"
#include "Characters/GP_BaseCharacter.h"

// Called when the game starts
void UGP_WidgetComponent::BeginPlay()
{
	Super::BeginPlay();
	InitAbilitySystemData();
	if (!IsASCInitialized())
	{
		m_character->OnASCInitilized.AddDynamic(this, &ThisClass::OnASCInitialized);
	}
}

void UGP_WidgetComponent::InitAbilitySystemData()
{
	m_character = Cast<AGP_BaseCharacter>(GetOwner());
	m_abilitySystemComponent = Cast<UGP_AbilitySystemComponent>(m_character->GetAbilitySystemComponent());
	m_attributeSet = Cast<UGP_AttributeSet>(m_character->GetAttributeSet());
}

bool UGP_WidgetComponent::IsASCInitialized() const
{
	return m_abilitySystemComponent.IsValid() && m_attributeSet.IsValid();
}

void UGP_WidgetComponent::OnASCInitialized(UAbilitySystemComponent* ASC, UAttributeSet* AS)
{
	m_abilitySystemComponent = Cast<UGP_AbilitySystemComponent>(ASC);
	m_attributeSet = Cast<UGP_AttributeSet>(AS);
	
	// TODO: Check if the Attribute Set has been initialized with the first GE
	// If not, bind to some delegate that will be broadcast when it is initialized 
}


