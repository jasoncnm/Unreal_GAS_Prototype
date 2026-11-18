// Copyright Jason Mao


#include "GAS_Prototype/Public/Characters/GP_BaseCharacter.h"
#include "AbilitySystemComponent.h"


void AGP_BaseCharacter::GiveStartUpAbilities()
{
	if (!IsValid(GetAbilitySystemComponent())) return;
	
	for (const auto& ability : m_startUpAbilities)
	{
		FGameplayAbilitySpec abilitySpec = FGameplayAbilitySpec(ability);
		GetAbilitySystemComponent()->GiveAbility(abilitySpec);		
	}
}

AGP_BaseCharacter::AGP_BaseCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	
	// NOTE: Tick and refresh bone transforms whether rendered or not - for bone updates on a dedicated server
	GetMesh()->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
	
}

UAbilitySystemComponent* AGP_BaseCharacter::GetAbilitySystemComponent() const
{
	return nullptr;
}
