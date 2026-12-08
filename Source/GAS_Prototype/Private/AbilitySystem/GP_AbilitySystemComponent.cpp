// Copyright Jason Mao


#include "AbilitySystem/GP_AbilitySystemComponent.h"

#include "GameplayTag/GPTags.h"
#include "Iris/ReplicationState/ReplicationStateUtil.h"

void UGP_AbilitySystemComponent::OnGiveAbility(FGameplayAbilitySpec& AbilitySpec)
{
	Super::OnGiveAbility(AbilitySpec);
	HandleAutoActivatedAbility(AbilitySpec);
}

void UGP_AbilitySystemComponent::OnRep_ActivateAbilities()
{
	Super::OnRep_ActivateAbilities();
	
	FScopedAbilityListLock AbilityListLock(*this);
	TArray<FGameplayAbilitySpec> & abilitySpecs = GetActivatableAbilities();
	
	for (auto & abilitySpec : abilitySpecs)
	{
		HandleAutoActivatedAbility(abilitySpec);
	}
}

void UGP_AbilitySystemComponent::SetAbilityLevel(TSubclassOf<UGameplayAbility> abilityClass, int32 level)
{
	if (!IsValid(GetAvatarActor())) return;
	if (!GetAvatarActor()->HasAuthority()) return;
	
	if (FGameplayAbilitySpec * abilitySpec = FindAbilitySpecFromClass(abilityClass))
	{
		abilitySpec->Level = level;
		MarkAbilitySpecDirty(*abilitySpec);
	}
}

void UGP_AbilitySystemComponent::AddAbilityLevel(TSubclassOf<UGameplayAbility> abilityClass, int32 level)
{
	if (!IsValid(GetAvatarActor())) return;
	if (!GetAvatarActor()->HasAuthority()) return;
	
	if (FGameplayAbilitySpec * abilitySpec = FindAbilitySpecFromClass(abilityClass))
	{
		abilitySpec->Level += level;
		MarkAbilitySpecDirty(*abilitySpec);
	}
}

void UGP_AbilitySystemComponent::HandleAutoActivatedAbility(const FGameplayAbilitySpec& AbilitySpec)
{
	if (!IsValid(AbilitySpec.Ability)) return;
	
	FGameplayTagContainer tags = AbilitySpec.Ability->GetAssetTags();
	for (const FGameplayTag& tag : tags)
	{
		if (tag.MatchesTagExact(GPTags::GPAbilities::ActivateOnGiven))
		{
			TryActivateAbility(AbilitySpec.Handle);
			return; 
		}
	}
}
