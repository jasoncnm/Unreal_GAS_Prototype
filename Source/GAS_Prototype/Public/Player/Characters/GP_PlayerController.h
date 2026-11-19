// Copyright Jason Mao

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GP_PlayerController.generated.h"

struct FGameplayTag;
class UAbilitySystemComponent;

UCLASS()
class GAS_PROTOTYPE_API AGP_PlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	virtual void SetupInputComponent() override;

private:
	UPROPERTY(EditDefaultsOnly, Category="GAS|Input")
	TArray<TObjectPtr<class UInputMappingContext>> m_inputMappingContexts;

	UPROPERTY(EditDefaultsOnly, Category="GAS|Input|Movement")
	TObjectPtr<class UInputAction> m_jumpAction;

	UPROPERTY(EditDefaultsOnly, Category="GAS|Input|Movement")
	TObjectPtr<class UInputAction> m_moveAction;

	UPROPERTY(EditDefaultsOnly, Category="GAS|Input|Movement")
	TObjectPtr<class UInputAction> m_lookAction;

	UPROPERTY(EditDefaultsOnly, Category="GAS|Input|Abilities")
	TObjectPtr<class UInputAction> m_primaryAction;

	UPROPERTY(EditDefaultsOnly, Category="GAS|Input|Abilities")
	TObjectPtr<class UInputAction> m_secondaryAction;

	UPROPERTY(EditDefaultsOnly, Category="GAS|Input|Abilities")
	TObjectPtr<class UInputAction> m_tertiaryAction;


	void Primary();
	void Secondary();
	void Tertiary();
	void ActivateAbility(FGameplayTag abilityTag) const;
	void Jump();
	void StopJumping();
	void Move(const struct FInputActionValue& value);
	void Look(const struct FInputActionValue& value);
};
