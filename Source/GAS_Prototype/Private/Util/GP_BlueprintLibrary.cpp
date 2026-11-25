// Copyright Jason Mao


#include "Util/GP_BlueprintLibrary.h"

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


