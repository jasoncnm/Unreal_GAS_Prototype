// Copyright Jason Mao

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/GP_GameplayAbility.h"
#include "GP_Primary.generated.h"

/**
 * 
 */
UCLASS()
class GAS_PROTOTYPE_API UGP_Primary : public UGP_GameplayAbility
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category="GAS|Abilities")
	TArray<AActor*> HitBoxOverlapTest();
	
	UFUNCTION(BlueprintCallable, Category="GAS|Abilities")
	void SentHitReactEventToActors(const TArray<AActor*>& hitActors);
	
private:
	
	void DrawHitBoxOverlapDebug(const TArray<FOverlapResult> overlapResults, const FVector & hitLocation) const;
	
	UPROPERTY(EditDefaultsOnly, Category="GAS|Abilities")
	float m_hitRadius = 100.f;
	UPROPERTY(EditDefaultsOnly, Category="GAS|Abilities")
	float m_hitForwardOffset = 200.f;
	UPROPERTY(EditDefaultsOnly, Category="GAS|Abilities")
	float m_hitElevationOffset = 20.f;
};
