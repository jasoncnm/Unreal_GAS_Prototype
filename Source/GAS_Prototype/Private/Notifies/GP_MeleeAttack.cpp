// Copyright Jason Mao


#include "Notifies/GP_MeleeAttack.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Characters/GP_PlayerCharacter.h"
#include "GameplayTag/GPTags.h"
#include "Kismet/KismetSystemLibrary.h"

TArray<FHitResult> UGP_MeleeAttack::PerformSphereTrace(USkeletalMeshComponent* meshComp)
{
	TArray<FHitResult> hits;

	FTransform socketTransform = meshComp->GetSocketTransform(m_socketName);
	FVector start = socketTransform.GetLocation();

	FVector extendedSocketDir = socketTransform.GetRotation().GetForwardVector() * m_socketExtensionOffset;
	FVector end = start - extendedSocketDir;
	
	TArray<AActor*> ignoreActors = { meshComp->GetOwner() };

	UKismetSystemLibrary::SphereTraceMulti(meshComp, start, end, m_sphereTraceRadius,
	                                       UEngineTypes::ConvertToTraceType(ECC_Visibility),
	                                       false, ignoreActors, EDrawDebugTrace::None, hits,
	                                       true);

	return hits;
}

void UGP_MeleeAttack::SendEventsToActors(USkeletalMeshComponent* meshComp, TArray<FHitResult> hits)
{
	AGP_BaseCharacter* meshCharacter = Cast<AGP_BaseCharacter>(meshComp->GetOwner());
	if (!IsValid(meshCharacter) || !IsValid(meshCharacter->GetAbilitySystemComponent())) return;

	for (FHitResult hit : hits)
	{
		AActor* hitActor = hit.GetActor();
		AGP_PlayerCharacter* playerCharacter = Cast<AGP_PlayerCharacter>(hitActor);
		
		if (!IsValid(playerCharacter)) continue;
		
		FGameplayEffectContextHandle effectContext = 
			meshCharacter->GetAbilitySystemComponent()->MakeEffectContext();

		effectContext.AddHitResult(hit);
		if (playerCharacter->IsAlive())
		{
			FGameplayEventData payload;
			payload.Target = playerCharacter;
			payload.ContextHandle = effectContext;
			UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(meshComp->GetOwner(),
			                                                         GPTags::Events::Enemy::MeleeTraceHit,
			                                                         payload);
		}
	}
}

void UGP_MeleeAttack::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
                                 float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);

	if (!IsValid(MeshComp) || !IsValid(MeshComp->GetOwner())) return;
	
	TArray<FHitResult> hits = PerformSphereTrace(MeshComp);
	
	SendEventsToActors(MeshComp, hits);
}
