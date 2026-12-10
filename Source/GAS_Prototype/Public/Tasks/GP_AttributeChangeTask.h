// Copyright Jason Mao

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "GP_AttributeChangeTask.generated.h"

struct FOnAttributeChangeData;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnAttributeChanged,
                                               FGameplayAttribute, attribute,
                                               float, newValue, float, oldValue);

/**
 * 
 */
UCLASS(BlueprintType, meta = (ExposedAsyncProxy = AsyncTask))
class GAS_PROTOTYPE_API UGP_AttributeChangeTask : public UBlueprintAsyncActionBase
{
	GENERATED_BODY()
	
public:
	UPROPERTY(BlueprintAssignable, meta = (DisplayName = "On Attribute Changed"))
	FOnAttributeChanged m_onAttributeChanged;

	UFUNCTION(BlueprintCallable, meta = (BlueprintInternalUseOnly = "true"))
	static UGP_AttributeChangeTask* ListenForAttributeChange(UAbilitySystemComponent* abilitySystemComponent,
	                                                         FGameplayAttribute attribute); 
	
	UFUNCTION(BlueprintCallable)
	void EndTask();
	
	void AttributeChanged(const FOnAttributeChangeData &data);
	
	TWeakObjectPtr<UAbilitySystemComponent> m_asc;
	FGameplayAttribute m_attributeToListenFor;
};
