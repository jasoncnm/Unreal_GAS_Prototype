// Copyright Jason Mao

#pragma once

#include "CoreMinimal.h"
#include "GP_BlueprintLibrary.generated.h"

UENUM(BlueprintType)
enum class EHitDirection : uint8
{
	Left,
	Right,
	Front,
	Back
};

UCLASS()
class GAS_PROTOTYPE_API UGP_BlueprintLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
	UFUNCTION(BlueprintPure)
	static EHitDirection GetHitDirection(FVector targetForward, FVector toInstigator); 
	
	UFUNCTION(BlueprintPure)
	static FName GetHitDirectionName(EHitDirection hitDirection);
	
};
