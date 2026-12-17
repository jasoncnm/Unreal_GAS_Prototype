// Copyright Jason Mao

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/Character.h"
#include "GP_BaseCharacter.generated.h"

namespace GASTags
{
	extern GAS_PROTOTYPE_API const FName player;
}

struct FOnAttributeChangeData;
class UAttributeSet;
class UGameplayEffect;
class UGameplayAbility;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FASCInitilized, UAbilitySystemComponent*, ASC, UAttributeSet*, AS);

UCLASS(Abstract)
class GAS_PROTOTYPE_API AGP_BaseCharacter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, Category="GAS|Abilities", meta = (DisplayName = "Startup Abilities"))
	TArray<TSubclassOf<UGameplayAbility>> m_startUpAbilities;

	UPROPERTY(EditDefaultsOnly, Category="GAS|Effects", meta = (DisplayName = "Initilize Attribute Effect"))
	TSubclassOf<UGameplayEffect> m_initializeAttributeEffect;

	UPROPERTY(EditDefaultsOnly, Category="GAS|Effects", meta = (DisplayName = "Reset Attribute Effect"))
	TSubclassOf<UGameplayEffect> m_resetAttributeEffect;
	
	UPROPERTY(BlueprintReadOnly, meta = (AllowPrivateAccess = true), Replicated)
	bool bAlive = true;
		
protected:
	void GiveStartUpAbilities();
	void InitializeAttributes() const;
	
	void OnHealthChanged(const FOnAttributeChangeData & attributeChangeData);
	virtual void HandleDeath();
	
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
public:
	AGP_BaseCharacter();
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual UAttributeSet* GetAttributeSet() const { return nullptr; }
	
	bool IsAlive() const { return bAlive; }
	void SetAlive(const bool bAliveStatus) { bAlive = bAliveStatus; }
	
	UPROPERTY(BlueprintAssignable)
	FASCInitilized OnASCInitilized;
	
	UFUNCTION(BlueprintCallable, Category="GAS|Death")
	virtual void HandleRespawn();
	
	UFUNCTION(BlueprintCallable, Category="GAS|Attributes")
	void ResetAttributes();
	
	UFUNCTION(BlueprintImplementableEvent)
	void RotateToTarget(AActor* rotateTarget);
};

