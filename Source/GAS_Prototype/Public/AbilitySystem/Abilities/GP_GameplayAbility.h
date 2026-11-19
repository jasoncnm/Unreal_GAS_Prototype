// Copyright Jason Mao

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "GP_GameplayAbility.generated.h"

/**
 * 
 */
UCLASS()
class GAS_PROTOTYPE_API UGP_GameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="GAS|Debug")
	bool drawDebug = false;
	
};
