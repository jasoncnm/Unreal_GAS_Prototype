// Copyright Jason Mao


#include "UI/GP_WidgetComponent.h"

#include "AbilitySystem/GP_AbilitySystemComponent.h"
#include "AbilitySystem/GP_AttributeSet.h"
#include "Characters/GP_BaseCharacter.h"
#include "DynamicMesh/DynamicMesh3.h"

// Called when the game starts
void UGP_WidgetComponent::BeginPlay()
{
	Super::BeginPlay();
	InitAbilitySystemData();
	if (!IsASCInitialized())
	{
		m_character->OnASCInitilized.AddDynamic(this, &ThisClass::OnASCInitialized);
		return;
	}
	
	InitializeAttributeDelegate();
}

void UGP_WidgetComponent::InitializeAttributeDelegate()
{
	if (!m_attributeSet->bAttributeInitialized)
	{
		m_attributeSet->OnAttributeInitialized.AddDynamic(this, &ThisClass::BindToAttributeChanges);
	}
	else
	{
		BindToAttributeChanges();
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
	
	if (!IsASCInitialized()) return;
	InitializeAttributeDelegate();
}

void UGP_WidgetComponent::BindToAttributeChanges()
{
	printf("BindToAttributeChanges\n");
	
	// TODO: List for changes to Gamplay attributes and update widget accordingly
	
}


