// Copyright Jason Mao

#pragma once

#include "CoreMinimal.h"
#include "GP_BaseCharacter.h"
#include "GP_PlayerCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;

UCLASS()
class GAS_PROTOTYPE_API AGP_PlayerCharacter : public AGP_BaseCharacter
{
	GENERATED_BODY()

public:
	AGP_PlayerCharacter();
	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual UAttributeSet* GetAttributeSet() const override;
private:
	UPROPERTY(VisibleAnywhere, Category= "Camera")
	TObjectPtr<USpringArmComponent> m_cameraBoom;

	UPROPERTY(VisibleAnywhere, Category= "Camera")
	TObjectPtr<UCameraComponent> m_followCamera;
};
