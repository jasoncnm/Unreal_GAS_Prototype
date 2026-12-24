// Copyright Jason Mao

#pragma once

#include "CoreMinimal.h"
#include "GP_BlueprintLibrary.generated.h"

struct FGameplayTag;
class UGameplayEffect;
struct FGameplayEventData;

UENUM(BlueprintType)
enum class EHitDirection : uint8
{
	Left,
	Right,
	Front,
	Back
};

USTRUCT(BlueprintType)
struct FClosestActorWithTagResult
{
	GENERATED_BODY()
	
	UPROPERTY(BlueprintReadWrite)
	TWeakObjectPtr<AActor> actor;
	
	UPROPERTY(BlueprintReadWrite)
	float distance{0.0f};
};

UCLASS()
class GAS_PROTOTYPE_API UGP_BlueprintLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure)
	static EHitDirection GetHitDirection(FVector targetForward, FVector toInstigator); 
	
	UFUNCTION(BlueprintPure)
	static FName GetHitDirectionName(EHitDirection hitDirection);

	UFUNCTION(BlueprintCallable)
	static FClosestActorWithTagResult FindClosestActorWithTag(const UObject* worldContextObject,
	                                                          const FVector& origin,
	                                                          const FName& tag);
	UFUNCTION(BlueprintCallable)
	static void SandDamageEventToPlayer(AActor* target,
	                                    const TSubclassOf<UGameplayEffect>& damageEffect,
	                                    const FGameplayEventData& payload,
	                                    const FGameplayTag& dataTag, float damage);

};
