// Copyright Rohit VFS 2023-2024

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MyLivingOrganismSpawner.generated.h"

class ALivingOrganism;
class ADestructibleStructure;

UCLASS()
class ALIENVPREDATOR_API AMyLivingOrganismSpawner : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AMyLivingOrganismSpawner();

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float SpawnDelay;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<ALivingOrganism> ClassToSpawn;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<ADestructibleStructure> StructureClassToSpawn;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	int32 StructuresToSpawnAtStart;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UFUNCTION()
	void SpawnLivingOrganism();

	UFUNCTION()
	void SpawnDestructibleStructures();

	UFUNCTION()
	void OnPredatorFired(AActor* TargetActor);

	UFUNCTION()
	void OnStructureDestroyed(AActor* DestroyedStructure);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:

	FTimerHandle SpawnHandle;

};
