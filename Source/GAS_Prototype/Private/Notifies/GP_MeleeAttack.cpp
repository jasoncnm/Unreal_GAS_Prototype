// Copyright Jason Mao


#include "Notifies/GP_MeleeAttack.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Characters/GP_PlayerCharacter.h"
#include "GameplayTag/GPTags.h"
#include "Kismet/KismetSystemLibrary.h"

TArray<FHitResult> UGP_MeleeAttack::PerformSphereTrace(USkeletalMeshComponent* meshComp) const
{
	TArray<FHitResult> hits;

	FTransform socketTransform = meshComp->GetSocketTransform(m_socketName);
	FVector start = socketTransform.GetLocation();

	FVector extendedSocketDir = socketTransform.GetRotation().GetForwardVector() * m_socketExtensionOffset;
	FVector end = start - extendedSocketDir;

	TArray<AActor*> ignoreActors = {meshComp->GetOwner()};

	EDrawDebugTrace::Type debugTraceType = EDrawDebugTrace::None;
	if (m_drawDebugs) debugTraceType = EDrawDebugTrace::ForDuration;

	UKismetSystemLibrary::SphereTraceMulti(meshComp, start, end, m_sphereTraceRadius,
	                                       UEngineTypes::ConvertToTraceType(ECC_Visibility),
	                                       false, ignoreActors, debugTraceType, hits,
	                                       true);

	return hits;
}

void UGP_MeleeAttack::SendEventsToActors(const USkeletalMeshComponent* meshComp, const TArray<FHitResult> &hits) const
{
	for (const FHitResult & hit : hits)
	{
		AGP_PlayerCharacter* playerCharacter = Cast<AGP_PlayerCharacter>(hit.GetActor());

		if (!IsValid(playerCharacter) || !playerCharacter->IsAlive()) continue;

		const UAbilitySystemComponent * asc = playerCharacter->GetAbilitySystemComponent();
		if (!IsValid(asc)) continue;

		FGameplayEffectContextHandle effectContext = asc->MakeEffectContext();
		effectContext.AddHitResult(hit);
		
		FGameplayEventData payload;
		payload.Target = playerCharacter;
		payload.ContextHandle = effectContext;
		payload.Instigator = meshComp->GetOwner();
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(meshComp->GetOwner(),
		                                                         GPTags::Events::Enemy::MeleeTraceHit,
		                                                         payload);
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
