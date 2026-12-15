// Copyright Jason Mao


#include "GAS_Prototype/Public/Characters/GP_BaseCharacter.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystem/GP_AttributeSet.h"
#include "Net/UnrealNetwork.h"


namespace GASTags
{
	const FName player = FName("Player");
}

void AGP_BaseCharacter::GiveStartUpAbilities()
{
	if (!IsValid(GetAbilitySystemComponent())) return;
	
	for (const auto& ability : m_startUpAbilities)
	{
		FGameplayAbilitySpec abilitySpec = FGameplayAbilitySpec(ability);
		GetAbilitySystemComponent()->GiveAbility(abilitySpec);		
	}
}

void AGP_BaseCharacter::InitializeAttributes() const
{
	checkf(IsValid(m_initializeAttributeEffect), TEXT("InitializeAttributEffect not set."));

	FGameplayEffectContextHandle contextHandle = GetAbilitySystemComponent()->MakeEffectContext();
	FGameplayEffectSpecHandle specHandle =
		GetAbilitySystemComponent()->MakeOutgoingSpec(m_initializeAttributeEffect, 1.f, contextHandle);
	GetAbilitySystemComponent()->ApplyGameplayEffectSpecToSelf(*specHandle.Data.Get());

	Cast<UGP_AttributeSet>(GetAttributeSet())->PostAttributeInitialized();
}

void AGP_BaseCharacter::ResetAttributes()
{
	checkf(IsValid(m_resetAttributeEffect), TEXT("ResetAttribteEffect not set."));

	FGameplayEffectContextHandle contextHandle = GetAbilitySystemComponent()->MakeEffectContext();
	FGameplayEffectSpecHandle specHandle =
		GetAbilitySystemComponent()->MakeOutgoingSpec(m_resetAttributeEffect, 1.f, contextHandle);
	GetAbilitySystemComponent()->ApplyGameplayEffectSpecToSelf(*specHandle.Data.Get());
	
}

void AGP_BaseCharacter::OnHealthChanged(const FOnAttributeChangeData& attributeChangeData)
{
	if (attributeChangeData.NewValue <= 0.f)
	{
		HandleDeath();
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

void AGP_BaseCharacter::HandleRespawn()
{
	bAlive = true;
}

void AGP_BaseCharacter::HandleDeath()
{
	bAlive = false;
	
	if (IsValid(GEngine))
	{
		GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red,
		                                 FString::Printf(TEXT("%s has died!"), *GetName()));
	}
}

void AGP_BaseCharacter::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ThisClass, bAlive);
}
