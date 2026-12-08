// Copyright Jason Mao

#pragma once

#include "AbilitySystem/GP_AttributeSet.h"

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GP_AttributeWidget.generated.h"

/**
 * 
 */
UCLASS()
class GAS_PROTOTYPE_API UGP_AttributeWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="GAS|Attributes", meta = (DisplayName="Attribute"))
	FGameplayAttribute m_attribute;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="GAS|Attributes", meta = (DisplayName="Max Attribute"))
	FGameplayAttribute m_maxAttribute;

	void OnAttributeChanged(const TTuple<FGameplayAttribute, FGameplayAttribute>& pair,
	                        UGP_AttributeSet* attributeSet);
	bool MatchesAttributes(const TTuple<FGameplayAttribute, FGameplayAttribute>& pair) const;
	
	UFUNCTION(BlueprintImplementableEvent, meta = (DisplayName = "On Attribute Change"))
	void BP_OnAttributeChange(float newValue, float newMaxValue);
	
};
