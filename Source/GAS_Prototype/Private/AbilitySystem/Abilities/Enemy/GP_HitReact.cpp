// Copyright Jason Mao


#include "AbilitySystem/Abilities/Enemy/GP_HitReact.h"

void UGP_HitReact::CacheHitDirectionVectors(AActor* Instigator)
{
	m_avatarForward = GetAvatarActorFromActorInfo()->GetActorForwardVector();
	
	FVector avatarLoc = GetAvatarActorFromActorInfo()->GetActorLocation();
	FVector instigatorLoc = Instigator->GetActorLocation();
	
	m_toInstigator = instigatorLoc - avatarLoc;
	m_toInstigator.Normalize();
}
