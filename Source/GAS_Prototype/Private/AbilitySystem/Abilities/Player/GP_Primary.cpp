// Copyright Jason Mao


#include "AbilitySystem/Abilities/Player/GP_Primary.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "Engine/OverlapResult.h"
#include "GameplayTag/GPTags.h"

TArray<AActor*> UGP_Primary::HitBoxOverlapTest()
{
	TArray<AActor*> actorsToIgnore;
	actorsToIgnore.Add(GetAvatarActorFromActorInfo());

	// Ensure that the overlap test ignores the Avatar actor
	FCollisionQueryParams queryParams;
	queryParams.AddIgnoredActors(actorsToIgnore);

	FCollisionResponseParams responseParams;
	responseParams.CollisionResponse.SetAllChannels(ECR_Ignore);
	responseParams.CollisionResponse.SetResponse(ECC_Pawn, ECR_Block);

	TArray<FOverlapResult> overlapResults;
	FCollisionShape sphere = FCollisionShape::MakeSphere(m_hitRadius);

	const FVector forward = GetAvatarActorFromActorInfo()->GetActorForwardVector() * m_hitForwardOffset;
	const FVector hitLocation = GetAvatarActorFromActorInfo()->GetActorLocation() +
		forward + FVector(0, 0, m_hitElevationOffset);

	GetWorld()->OverlapMultiByChannel(overlapResults, hitLocation, FQuat::Identity,
	                                  ECC_Visibility, sphere, queryParams, responseParams);

	TArray<AActor*> actorsHit;

	for (const auto& result : overlapResults)
	{
		if (!IsValid(result.GetActor())) continue;
		actorsHit.Add(result.GetActor());
	}

	if (m_drawDebug)
	{
		DrawHitBoxOverlapDebug(overlapResults, hitLocation);
	}

	return actorsHit;
}

void UGP_Primary::SentHitReactEventToActors(const TArray<AActor*>& hitActors)
{
	for (auto actor : hitActors)
	{
		FGameplayEventData playload;
		playload.Instigator = GetAvatarActorFromActorInfo();
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(actor, GPTags::Events::Enemy::HitReact, playload);
	}
}

void UGP_Primary::DrawHitBoxOverlapDebug(const TArray<FOverlapResult> overlapResults, const FVector& hitLocation) const
{
	DrawDebugSphere(GetWorld(), hitLocation, m_hitRadius, 16, FColor::Red, false, 3.0f);
		
	for (auto & result : overlapResults)
	{
		if (IsValid(result.GetActor()))
		{
			FVector debugLocation = result.GetActor()->GetActorLocation();
			debugLocation.Z += 100.f;
			DrawDebugSphere(GetWorld(), debugLocation, 30.f, 10, FColor::Green, false, 3.0f);
		}
			
	}
}
