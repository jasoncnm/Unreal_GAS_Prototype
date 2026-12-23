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
	
	TArray<FHitResult> PerformSphereTrace(USkeletalMeshComponent * meshComp) const;
	
	void SendEventsToActors(const USkeletalMeshComponent* meshComp, const TArray<FHitResult> &hits) const;
	
	UPROPERTY(EditAnywhere, Category="GAS|Debugs", meta = (DisplayName = "Draw Debugs"))
	bool m_drawDebugs = true;
	
	UPROPERTY(EditAnywhere, Category="GAS|Socket", meta = (DisplayName = "Socket Name"))
	FName m_socketName{"FX_Trail_01_R"};
	
	UPROPERTY(EditAnywhere, Category="GAS|Socket", meta = (DisplayName = "Socket Extension Offset"))
	float m_socketExtensionOffset{40.0f};
	
	UPROPERTY(EditAnywhere, Category="GAS|Socket", meta = (DisplayName = "Sphere Trace Radius"))
	float m_sphereTraceRadius{60.0f};
	
public:
	virtual void NotifyTick(USkeletalMeshComponent* MeshComp,
	                        UAnimSequenceBase* Animation,
	                        float FrameDeltaTime,
	                        const FAnimNotifyEventReference& EventReference) override;
};
