// Copyright Jason Mao


#include "Player/GP_PlayerState.h"
#include "AbilitySystemComponent.h"

AGP_PlayerState::AGP_PlayerState()
{
	SetNetUpdateFrequency(100.f);

	m_abilitySystemComp = CreateDefaultSubobject<UAbilitySystemComponent>("AbilitySystemComponent");
	m_abilitySystemComp->SetIsReplicated(true);
	m_abilitySystemComp->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
}

UAbilitySystemComponent* AGP_PlayerState::GetAbilitySystemComponent() const
{
	return m_abilitySystemComp;
}
