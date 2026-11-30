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
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
private:
	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UAbilitySystemComponent> m_abilitySystemComponent;

	UPROPERTY()
	TObjectPtr<UAttributeSet> m_attributeSet;

};
