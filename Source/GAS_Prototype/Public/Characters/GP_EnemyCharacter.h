// Copyright Jason Mao

#pragma once

#include "CoreMinimal.h"
#include "GP_BaseCharacter.h"
#include "GP_EnemyCharacter.generated.h"

class UAttributeSet;

UCLASS()
class GAS_PROTOTYPE_API AGP_EnemyCharacter : public AGP_BaseCharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AGP_EnemyCharacter();
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual UAttributeSet* GetAttributeSet() const override;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GAS|AI", meta = (DisplayName = "Acceptance Radius"))
	float m_acceptanceRadius{500.f};
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GAS|AI", meta = (DisplayName = "Min Attack Delay"))
	float m_minAttackDelay{.1f};
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GAS|AI", meta = (DisplayName = "Max Attack Delay"))
	float m_maxAttackDelay{.5f};

	UFUNCTION(BlueprintImplementableEvent)
	float GetTimelineLength();
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void HandleDeath() override;
	
private:
	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UAbilitySystemComponent> m_abilitySystemComponent;

	UPROPERTY()
	TObjectPtr<UAttributeSet> m_attributeSet;

};
