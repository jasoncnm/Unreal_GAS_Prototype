// Copyright Jason Mao

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/GP_GameplayAbility.h"
#include "GP_HitReact.generated.h"

/**
 * 
 */
UCLASS()
class GAS_PROTOTYPE_API UGP_HitReact : public UGP_GameplayAbility
{
	GENERATED_BODY()
	
public:
	
	UFUNCTION(BlueprintCallable, Category="GAS|Abilities")
	void CacheHitDirectionVectors(AActor* Instigator);
	
	UPROPERTY(BlueprintReadOnly, Category="GAS|Abilities")
	FVector m_avatarForward;
	
	UPROPERTY(BlueprintReadOnly, Category="GAS|Abilities")
	FVector m_toInstigator;
};
