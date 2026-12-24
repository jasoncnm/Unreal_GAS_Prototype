// Copyright Jason Mao


#include "Util/GP_BlueprintLibrary.h"

#include "AbilitySystem/GP_AttributeSet.h"
#include "Characters/GP_BaseCharacter.h"
#include "Characters/GP_PlayerCharacter.h"
#include "GameplayTag/GPTags.h"
#include "Kismet/GameplayStatics.h"

EHitDirection UGP_BlueprintLibrary::GetHitDirection(FVector targetForward, FVector toInstigator)
{
	const float dot = FVector::DotProduct(targetForward, toInstigator);
	
	if (dot < -0.5f)
	{
		return EHitDirection::Back;
	}
	
	if (dot < 0.5f)
	{
		// left or right
		FVector cross = FVector::CrossProduct(targetForward, toInstigator);
		if (cross.Z < 0)
		{
			return EHitDirection::Left;
		}
		return EHitDirection::Right;
	}
	
	return EHitDirection::Front;
	
}

FName UGP_BlueprintLibrary::GetHitDirectionName(EHitDirection hitDirection)
{
	switch (hitDirection)
	{
	case EHitDirection::Left: return FName("Left");
	case EHitDirection::Right: return FName("Right");
	case EHitDirection::Front: return FName("Front");
	case EHitDirection::Back: return FName("Back");
	default: return FName("None");
	}
}

FClosestActorWithTagResult UGP_BlueprintLibrary::FindClosestActorWithTag(const UObject* worldContextObject,
                                                                         const FVector& origin, const FName& tag)
{
	TArray<AActor*> actorsWithTag;
	UGameplayStatics::GetAllActorsWithTag(worldContextObject, tag, actorsWithTag);
	
	float closestDistance = TNumericLimits<float>::Max();
	AActor* closestActor = nullptr;
	
	for (AActor* actor : actorsWithTag)
	{
		if (!IsValid(actor)) continue;
		
		AGP_BaseCharacter * baseCharacter = Cast<AGP_BaseCharacter>(actor);
		if (!IsValid(baseCharacter) || !baseCharacter->IsAlive()) continue;
		
		float distance = FVector::Dist(origin, actor->GetActorLocation());
		if (distance < closestDistance)
		{
			closestDistance = distance;
			closestActor = actor;
		}
	}
	
	FClosestActorWithTagResult result;
	result.actor = closestActor;
	result.distance = closestDistance;
	
	return result;
}

void UGP_BlueprintLibrary::SendDamageEventToPlayer(AActor* target, const TSubclassOf<UGameplayEffect>& damageEffect,
	const FGameplayEventData& payload, const FGameplayTag& dataTag, float damage)
{
	AGP_PlayerCharacter * playerCharacter = Cast<AGP_PlayerCharacter>(target);
	if (!IsValid(playerCharacter) || !playerCharacter->IsAlive()) return;
	
	UGP_AttributeSet* attributeSet = Cast<UGP_AttributeSet>(playerCharacter->GetAttributeSet());
	if (!IsValid(attributeSet)) return;
	
	bool isFatal = attributeSet->GetHealth() - damage <= 0.0f;
	
	FGameplayTag eventTag = isFatal ? GPTags::Events::Player::Death : GPTags::Events::Player::HitReact;
	
	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(target, eventTag, payload);
	UAbilitySystemComponent * asc = playerCharacter->GetAbilitySystemComponent();
	if (!IsValid(asc)) return;
	
	FGameplayEffectContextHandle contextHandle = asc->MakeEffectContext();
	FGameplayEffectSpecHandle specHandle = asc->MakeOutgoingSpec(damageEffect, 1.0f, contextHandle);
	
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(specHandle, dataTag, -damage);
	asc->ApplyGameplayEffectSpecToSelf(*specHandle.Data.Get());
}


