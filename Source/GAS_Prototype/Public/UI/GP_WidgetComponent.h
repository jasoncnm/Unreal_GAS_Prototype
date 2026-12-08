// Copyright Jason Mao

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "Components/WidgetComponent.h"
#include "GP_WidgetComponent.generated.h"


class UAbilitySystemComponent;
class UAttributeSet;
class UGP_AttributeSet;
class UGP_AbilitySystemComponent;
class AGP_BaseCharacter;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class GAS_PROTOTYPE_API UGP_WidgetComponent : public UWidgetComponent
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, meta = (DisplayName = "Attribute Map"))
	TMap<FGameplayAttribute, FGameplayAttribute> m_attributeMap;
	
private:
	TWeakObjectPtr<AGP_BaseCharacter> m_character;
	TWeakObjectPtr<UGP_AbilitySystemComponent> m_abilitySystemComponent;
	TWeakObjectPtr<UGP_AttributeSet> m_attributeSet;
	
	void InitializeAttributeDelegate();
	void InitAbilitySystemData();
	void BindWidgetToAttributeChanges(UWidget* widgetObject,
	                                  const TTuple<FGameplayAttribute, FGameplayAttribute>& pair) const;
	bool IsASCInitialized() const;
	
	UFUNCTION()
	void OnASCInitialized(UAbilitySystemComponent* ASC, UAttributeSet * AS);
	
	UFUNCTION()
	void BindToAttributeChanges();
};
