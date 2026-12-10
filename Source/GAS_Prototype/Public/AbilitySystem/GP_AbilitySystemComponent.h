// Copyright Jason Mao

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "GP_AbilitySystemComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class GAS_PROTOTYPE_API UGP_AbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()
	
protected:
	virtual void OnGiveAbility(FGameplayAbilitySpec& AbilitySpec) override;
	virtual void OnRep_ActivateAbilities() override;
	
public:
	UFUNCTION(BlueprintCallable, Category="GAS|Abilities")
	void SetAbilityLevel(TSubclassOf<UGameplayAbility> abilityClass, int32 level);

	UFUNCTION(BlueprintCallable, Category="GAS|Abilities")
	void AddAbilityLevel(TSubclassOf<UGameplayAbility> abilityClass, int32 level = 1);

	
private:
	void HandleAutoActivatedAbility(const FGameplayAbilitySpec& AbilitySpec);
};
