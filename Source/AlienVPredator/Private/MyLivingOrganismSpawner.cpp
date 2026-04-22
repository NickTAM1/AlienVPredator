// Copyright Rohit VFS 2023-2024


#include "MyLivingOrganismSpawner.h"
#include "DestructibleStructure.h"
#include "LivingOrganism.h"
#include "Predator.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
AMyLivingOrganismSpawner::AMyLivingOrganismSpawner()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	SpawnDelay = 3.0f;
	StructuresToSpawnAtStart = 2;
}

// Called when the game starts or when spawned
void AMyLivingOrganismSpawner::BeginPlay()
{
	Super::BeginPlay();
	GetWorldTimerManager().SetTimer(SpawnHandle, this, &AMyLivingOrganismSpawner::SpawnLivingOrganism, SpawnDelay, true);
	SpawnDestructibleStructures();
}

void AMyLivingOrganismSpawner::SpawnLivingOrganism()
{
	if (ClassToSpawn == nullptr)
	{
		return;
	}

	FActorSpawnParameters MySpawnParams;
	MySpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	ALivingOrganism* SpawnedOrganism = GetWorld()->SpawnActor<ALivingOrganism>(ClassToSpawn, GetActorLocation(), GetActorForwardVector().Rotation(), MySpawnParams);
	if (APredator* Predator = Cast<APredator>(SpawnedOrganism))
	{
		Predator->OnPredatorFired.AddUniqueDynamic(this, &AMyLivingOrganismSpawner::OnPredatorFired);

		TArray<AActor*> Structures;
		UGameplayStatics::GetAllActorsOfClass(GetWorld(), ADestructibleStructure::StaticClass(), Structures);
		for (AActor* StructureActor : Structures)
		{
			if (ADestructibleStructure* Structure = Cast<ADestructibleStructure>(StructureActor))
			{
				Structure->OnStructureDestroyed.AddUniqueDynamic(Predator, &APredator::HandleStructureDestroyed);
			}
		}
	}
}

void AMyLivingOrganismSpawner::SpawnDestructibleStructures()
{
	if (StructureClassToSpawn == nullptr)
	{
		return;
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	for (int32 i = 0; i < StructuresToSpawnAtStart; ++i)
	{
		const FVector SpawnOffset(0.0f, i * 250.0f, 0.0f);
		ADestructibleStructure* SpawnedStructure = GetWorld()->SpawnActor<ADestructibleStructure>(StructureClassToSpawn, GetActorLocation() + SpawnOffset, FRotator::ZeroRotator, SpawnParams);
		if (SpawnedStructure != nullptr)
		{
			SpawnedStructure->OnStructureDestroyed.AddUniqueDynamic(this, &AMyLivingOrganismSpawner::OnStructureDestroyed);
		}
	}
}

void AMyLivingOrganismSpawner::OnPredatorFired(AActor* TargetActor)
{
	if (TargetActor == nullptr || GEngine == nullptr)
	{
		return;
	}

	GEngine->AddOnScreenDebugMessage(INDEX_NONE, 2.0f, FColor::Red, FString::Printf(TEXT("Predator fired at: %s"), *TargetActor->GetName()));
}

void AMyLivingOrganismSpawner::OnStructureDestroyed(AActor* DestroyedStructure)
{
	if (DestroyedStructure == nullptr || GEngine == nullptr)
	{
		return;
	}

	GEngine->AddOnScreenDebugMessage(INDEX_NONE, 2.0f, FColor::Yellow, FString::Printf(TEXT("Structure destroyed: %s"), *DestroyedStructure->GetName()));
}

// Called every frame
void AMyLivingOrganismSpawner::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

