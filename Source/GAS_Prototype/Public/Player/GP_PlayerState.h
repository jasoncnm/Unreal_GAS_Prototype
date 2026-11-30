// Copyright Jason Mao

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/PlayerState.h"
#include "GP_PlayerState.generated.h"


class UAttributeSet;

UCLASS()
class GAS_PROTOTYPE_API AGP_PlayerState : public APlayerState, public IAbilitySystemInterface
{
	GENERATED_BODY()
	
private:
	UPROPERTY(VisibleAnywhere, Category = "GAS|Abilities")
	TObjectPtr<UAbilitySystemComponent> m_abilitySystemComp;

	UPROPERTY()
	TObjectPtr<UAttributeSet> m_attributeSet;
	
public:
	AGP_PlayerState();
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;	
	
	UAttributeSet* GetAttributeSet() const { return m_attributeSet; }
};
