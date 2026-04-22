#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DamageInterface.h"
#include "DestructibleStructure.generated.h"

class AActor;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FStructureDestroyedEvent, AActor*, DestroyedStructure);

class UStaticMeshComponent;

UCLASS()
class ALIENVPREDATOR_API ADestructibleStructure : public AActor, public IDamageInterface
{
	GENERATED_BODY()
	
public:
	ADestructibleStructure();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Structure")
	float MaxHealth;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Structure")
	float DamagePerHit;

	UPROPERTY(BlueprintAssignable, Category = "Structure")
	FStructureDestroyedEvent OnStructureDestroyed;

	virtual void TakeLivingDamage_Implementation() override;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> StructureMesh;

private:
	float CurrentHealth;
};
