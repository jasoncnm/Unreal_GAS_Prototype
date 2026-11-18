// Copyright Jason Mao

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/Character.h"
#include "GP_BaseCharacter.generated.h"

class UGameplayAbility;

UCLASS(Abstract)
class GAS_PROTOTYPE_API AGP_BaseCharacter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

private:
	UPROPERTY(EditDefaultsOnly, Category="GAS|Abilities")
	TArray<TSubclassOf<UGameplayAbility>> m_startUpAbilities;

protected:
	void GiveStartUpAbilities();
public:
	AGP_BaseCharacter();
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
};

