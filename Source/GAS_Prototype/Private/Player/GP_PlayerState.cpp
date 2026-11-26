// Copyright Jason Mao


#include "Player/GP_PlayerState.h"
#include "AbilitySystem/GP_AbilitySystemComponent.h"
#include "AbilitySystem/GP_AttributeSet.h"

AGP_PlayerState::AGP_PlayerState()
{
	SetNetUpdateFrequency(100.f);

	m_abilitySystemComp = CreateDefaultSubobject<UGP_AbilitySystemComponent>("AbilitySystemComponent");
	m_abilitySystemComp->SetIsReplicated(true);
	m_abilitySystemComp->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
	
	m_attributeSet = CreateDefaultSubobject<UGP_AttributeSet>("m_attributeSet");

}

UAbilitySystemComponent* AGP_PlayerState::GetAbilitySystemComponent() const
{
	return m_abilitySystemComp;
}
