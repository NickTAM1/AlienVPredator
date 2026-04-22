// Copyright Rohit VFS 2023-2024

#pragma once

#include "CoreMinimal.h"
#include "LivingOrganism.h"
#include "DamageInterface.h"
#include "Predator.generated.h"

class AActor;
class AAlien;
class USphereComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPredatorFireEvent, AActor*, TargetActor);

/**
 * 
 */
UCLASS()
class ALIENVPREDATOR_API APredator : public ALivingOrganism , public IDamageInterface
{
	GENERATED_BODY()

public:

	APredator();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
	int32 HitThresholdToFire;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat")
	float FireRange;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Collision")
	TObjectPtr<USphereComponent> CollisionSphere;

	UPROPERTY(BlueprintAssignable, Category = "Combat")
	FPredatorFireEvent OnPredatorFired;

	void TakeLivingDamage_Implementation() override;

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void FireAtNearestAlien();

	UFUNCTION(BlueprintPure, Category = "Combat")
	int32 GetCurrentHitCount() const;

	UFUNCTION()
	void HandleStructureDestroyed(AActor* DestroyedStructure);

private:

	int32 CurrentHitCount;
	
};
