// Copyright Jason Mao


#include "AbilitySystem/Abilities/Enemy/GP_SearchForTarget.h"

#include "AbilitySystemComponent.h"
#include "AIController.h"
#include "Abilities/Tasks/AbilityTask_WaitDelay.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "Characters/GP_EnemyCharacter.h"
#include "GameplayTag/GPTags.h"
#include "Tasks/AITask_MoveTo.h"
#include "Util/GP_BlueprintLibrary.h"

UGP_SearchForTarget::UGP_SearchForTarget()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerOnly;
}

void UGP_SearchForTarget::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
                                          const FGameplayAbilityActorInfo* ActorInfo,
                                          const FGameplayAbilityActivationInfo ActivationInfo,
                                          const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	m_owningEnemy = Cast<AGP_EnemyCharacter>(GetAvatarActorFromActorInfo());
	check(m_owningEnemy.IsValid());

	m_owningAIController = Cast<AAIController>(m_owningEnemy->GetController());
	check(m_owningAIController.IsValid());

	StartSearch();

	m_waitGameplayEventTask =
		UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(this, GPTags::Events::Enemy::EndAttack);
	m_waitGameplayEventTask->EventReceived.AddDynamic(this, &ThisClass::EndAttackEventRecieved);
	m_waitGameplayEventTask->ReadyForActivation();
}

void UGP_SearchForTarget::StartSearch()
{
	if (m_drawDebug)
		GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Green,
		                                 "GP_SearchForTarget::StartSearch");
	if (!m_owningEnemy.IsValid()) return;

	float searchDelay = FMath::RandRange(m_owningEnemy->m_minAttackDelay, m_owningEnemy->m_maxAttackDelay);
	m_searchDelayTask = UAbilityTask_WaitDelay::WaitDelay(this, searchDelay);
	m_searchDelayTask->OnFinish.AddDynamic(this, &ThisClass::Search);
	m_searchDelayTask->ReadyForActivation();
}

void UGP_SearchForTarget::EndAttackEventRecieved(FGameplayEventData payload)
{
	StartSearch();
}

void UGP_SearchForTarget::Search()
{
	const FVector searchOrigin = GetAvatarActorFromActorInfo()->GetActorLocation();
	FClosestActorWithTagResult result =
		UGP_BlueprintLibrary::FindClosestActorWithTag(this, searchOrigin, GASTags::player);

	m_targetBaseCharacter = Cast<AGP_BaseCharacter>(result.actor);
	if (!m_targetBaseCharacter.IsValid() || !m_targetBaseCharacter->IsAlive())
	{
		StartSearch();
		return;
	}

	MoveToTargetAndAttack();
}

void UGP_SearchForTarget::MoveToTargetAndAttack()
{
	if (!m_owningEnemy.IsValid() || !m_owningAIController.IsValid()) return;
	if (!m_owningEnemy->IsAlive())
	{
		StartSearch();
		return;
	}

	float acceptanceRadius = m_owningEnemy->m_acceptanceRadius;
	m_moveToLoactionOrActorTask = UAITask_MoveTo::AIMoveTo(m_owningAIController.Get(),
	                                      FVector(),
	                                      m_targetBaseCharacter.Get(),
	                                      acceptanceRadius);
	m_moveToLoactionOrActorTask->OnMoveTaskFinished.AddUObject(this, &ThisClass::AttackTarget);
	m_moveToLoactionOrActorTask->ConditionalPerformMove();
}

void UGP_SearchForTarget::AttackTarget(TEnumAsByte<EPathFollowingResult::Type> result, AAIController* aiController)
{
	if (result != EPathFollowingResult::Success)
	{
		StartSearch();
		return;
	}
	
	m_owningEnemy->RotateToTarget(m_targetBaseCharacter.Get());
	
	float attackDelay = m_owningEnemy->GetTimelineLength();
	m_attackDelayTask = UAbilityTask_WaitDelay::WaitDelay(this, attackDelay);
	m_attackDelayTask->OnFinish.AddDynamic(this, &ThisClass::Attack);
	m_attackDelayTask->ReadyForActivation();
}

void UGP_SearchForTarget::Attack()
{
	FGameplayTag tag = GPTags::GPAbilities::Enemy::Attack;
	GetAbilitySystemComponentFromActorInfo()->TryActivateAbilitiesByTag(tag.GetSingleTagContainer());
}
