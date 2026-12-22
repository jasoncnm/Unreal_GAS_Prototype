// Copyright Jason Mao

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GP_Projectile.generated.h"

class UGameplayEffect;
class UProjectileMovementComponent;

UCLASS()
class GAS_PROTOTYPE_API AGP_Projectile : public AActor
{
	GENERATED_BODY()
	
	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;
	
	UPROPERTY(VisibleAnywhere, Category="GAS|Projectile", meta = (DisplayName = "Projectile Movement"))
	TObjectPtr<UProjectileMovementComponent> m_projectileMovement;
	
	UPROPERTY(EditDefaultsOnly, Category="GAS|Damage", meta = (DisplayName = "Damage Effect"))
	TSubclassOf<UGameplayEffect> m_damageEffect;

public:
	// Sets default values for this actor's properties
	AGP_Projectile();
	
	UFUNCTION(BlueprintImplementableEvent, Category="GAS|Projectile")
	void SpawnImpactEvent();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category= "GAS|Damage",
		meta = (DisplayName = "Damage", ExposeOnSpawn, ClampMin="0.0"))
	float m_damage{10.0f};

};
