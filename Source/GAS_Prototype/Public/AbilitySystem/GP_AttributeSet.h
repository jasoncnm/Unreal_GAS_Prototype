// Copyright Jason Mao

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AttributeSet.h"
#include "GP_AttributeSet.generated.h"

#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
 GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
 GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
 GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
 GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FAttributeInitialized);

UCLASS()
class GAS_PROTOTYPE_API UGP_AttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
	virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data) override;
	
	void PostAttributeInitialized();
	
	UPROPERTY(BlueprintAssignable)
	FAttributeInitialized OnAttributeInitialized;
	
	UPROPERTY(ReplicatedUsing=OnRep_AttributeInitialized)
	bool bAttributeInitialized;
	
	UFUNCTION()
	void OnRep_AttributeInitialized();
	
	// Health Attribute 
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing= OnRep_Health)
	FGameplayAttributeData Health;

	// MaxHealth Attribute 
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing= OnRep_MaxHealth)
	FGameplayAttributeData MaxHealth;

	// Mana Attribute 
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing= OnRep_Mana)
	FGameplayAttributeData Mana;

	// MaxMana Attribute 
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing= OnRep_MaxMana)
	FGameplayAttributeData MaxMana;


	UFUNCTION()
	void OnRep_Health(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_MaxHealth(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_Mana(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_MaxMana(const FGameplayAttributeData& OldValue);


	ATTRIBUTE_ACCESSORS(ThisClass, Health);
	ATTRIBUTE_ACCESSORS(ThisClass, MaxHealth);
	ATTRIBUTE_ACCESSORS(ThisClass, Mana);
	ATTRIBUTE_ACCESSORS(ThisClass, MaxMana);
};
