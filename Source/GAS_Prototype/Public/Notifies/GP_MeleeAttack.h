// Copyright Jason Mao

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "GP_MeleeAttack.generated.h"

/**
 * 
 */
UCLASS()
class GAS_PROTOTYPE_API UGP_MeleeAttack : public UAnimNotifyState
{
	GENERATED_BODY()
	
	TArray<FHitResult> PerformSphereTrace(USkeletalMeshComponent * meshComp);
	
	void SendEventsToActors(USkeletalMeshComponent* meshComp, TArray<FHitResult> hits);

public:
	
	UPROPERTY(EditDefaultsOnly, Category="GAS|Notifies", meta = (DisplayName = "Socket Name"))
	FName m_socketName{"FX_Trail_01_R"};
	
	UPROPERTY(EditDefaultsOnly, Category="GAS|Notifies", meta = (DisplayName = "Socket Extension Offset"))
	float m_socketExtensionOffset{40.0f};
	
	UPROPERTY(EditDefaultsOnly, Category="GAS|Notifies", meta = (DisplayName = "Sphere Trace Radius"))
	float m_sphereTraceRadius{60.0f};

	
	virtual void NotifyTick(USkeletalMeshComponent* MeshComp,
	                        UAnimSequenceBase* Animation,
	                        float FrameDeltaTime,
	                        const FAnimNotifyEventReference& EventReference) override;
};
