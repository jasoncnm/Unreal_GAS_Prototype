// Copyright Jason Mao


#include "Util/GP_BlueprintLibrary.h"

#include "Characters/GP_BaseCharacter.h"
#include "Kismet/GameplayStatics.h"

EHitDirection UGP_BlueprintLibrary::GetHitDirection(FVector targetForward, FVector toInstigator)
{
	const float dot = FVector::DotProduct(targetForward, toInstigator);
	
	if (dot < -0.5f)
	{
		return EHitDirection::Back;
	}
	
	if (dot < 0.5f)
	{
		// left or right
		FVector cross = FVector::CrossProduct(targetForward, toInstigator);
		if (cross.Z < 0)
		{
			return EHitDirection::Left;
		}
		return EHitDirection::Right;
	}
	
	return EHitDirection::Front;
	
}

FName UGP_BlueprintLibrary::GetHitDirectionName(EHitDirection hitDirection)
{
	switch (hitDirection)
	{
	case EHitDirection::Left: return FName("Left");
	case EHitDirection::Right: return FName("Right");
	case EHitDirection::Front: return FName("Front");
	case EHitDirection::Back: return FName("Back");
	default: return FName("None");
	}
}

FClosestActorWithTagResult UGP_BlueprintLibrary::FindClosestActorWithTag(const UObject* worldContextObject,
                                                                         const FVector& origin, const FName& tag)
{
	TArray<AActor*> actorsWithTag;
	UGameplayStatics::GetAllActorsWithTag(worldContextObject, tag, actorsWithTag);
	
	float closestDistance = TNumericLimits<float>::Max();
	AActor* closestActor = nullptr;
	
	for (AActor* actor : actorsWithTag)
	{
		if (!IsValid(actor)) continue;
		
		AGP_BaseCharacter * baseCharacter = Cast<AGP_BaseCharacter>(actor);
		if (!IsValid(baseCharacter) || !baseCharacter->IsAlive()) continue;
		
		float distance = FVector::Dist(origin, actor->GetActorLocation());
		if (distance < closestDistance)
		{
			closestDistance = distance;
			closestActor = actor;
		}
	}
	
	FClosestActorWithTagResult result;
	result.actor = closestActor;
	result.distance = closestDistance;
	
	return result;
}


