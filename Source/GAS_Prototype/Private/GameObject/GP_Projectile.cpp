// Copyright Jason Mao


#include "GameObject/GP_Projectile.h"

#include "AbilitySystemComponent.h"
#include "Characters/GP_PlayerCharacter.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "GameplayTag/GPTags.h"
#include "Util/GP_BlueprintLibrary.h"


// Sets default values
AGP_Projectile::AGP_Projectile()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;
	
	m_projectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>("Projectile Movement");
}


void AGP_Projectile::NotifyActorBeginOverlap(AActor* OtherActor)
{
	Super::NotifyActorBeginOverlap(OtherActor);
	
	AGP_PlayerCharacter * playerCharacter = Cast<AGP_PlayerCharacter>(OtherActor);
	if (!IsValid(playerCharacter) || !playerCharacter->IsAlive()) return;
	UAbilitySystemComponent * asc = playerCharacter->GetAbilitySystemComponent();
	if (!IsValid(asc) || !HasAuthority()) return;
	checkf(IsValid(m_damageEffect), TEXT("Damage Effect not set."));

	FGameplayEventData payload;
	payload.Instigator = GetOwner();
	payload.Target = playerCharacter;
	UGP_BlueprintLibrary::SendDamageEventToPlayer(playerCharacter,
	                                              m_damageEffect, payload,
	                                              GPTags::SetByCaller::Projectile, 
	                                              m_damage);
	
	SpawnImpactEvent();
	Destroy();
}
