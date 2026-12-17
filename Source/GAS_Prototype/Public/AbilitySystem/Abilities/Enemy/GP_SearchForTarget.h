// Copyright Jason Mao

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/GP_GameplayAbility.h"
#include "GP_SearchForTarget.generated.h"

namespace EPathFollowingResult
{
	enum Type : int;
}

class UAITask_MoveTo;
class AGP_BaseCharacter;
class UAbilityTask_WaitDelay;
class UAbilityTask_WaitGameplayEvent;
class AGP_EnemyCharacter;
class AAIController;
/**
 * 
 */
UCLASS()
class GAS_PROTOTYPE_API UGP_SearchForTarget : public UGP_GameplayAbility
{
	GENERATED_BODY()
	
	UPROPERTY()
	TObjectPtr<UAbilityTask_WaitGameplayEvent> m_waitGameplayEventTask;
	
	UPROPERTY()
	TObjectPtr<UAbilityTask_WaitDelay> m_searchDelayTask;
	
	UPROPERTY()
	TObjectPtr<UAbilityTask_WaitDelay> m_attackDelayTask;

	
	UPROPERTY()
	TObjectPtr<UAITask_MoveTo> m_moveToLoactionOrActorTask;
	
	UFUNCTION()
	void EndAttackEventRecieved(FGameplayEventData payload);
	
	UFUNCTION()
	void Search();
	
	UFUNCTION()
	void AttackTarget(TEnumAsByte<EPathFollowingResult::Type> result, AAIController* aiController);
	
	UFUNCTION()
	void Attack();
	
	void StartSearch();
	void MoveToTargetAndAttack();
 
public:
	UGP_SearchForTarget();

	TWeakObjectPtr<AGP_EnemyCharacter> m_owningEnemy;
	TWeakObjectPtr<AAIController> m_owningAIController;
	TWeakObjectPtr<AGP_BaseCharacter> m_targetBaseCharacter;

protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	                             const FGameplayAbilityActivationInfo ActivationInfo,
	                             const FGameplayEventData* TriggerEventData) override;
};
