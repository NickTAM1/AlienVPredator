#include "DestructibleStructure.h"
#include "Components/StaticMeshComponent.h"

ADestructibleStructure::ADestructibleStructure()
{
	PrimaryActorTick.bCanEverTick = false;

	StructureMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StructureMesh"));
	SetRootComponent(StructureMesh);

	MaxHealth = 100.0f;
	DamagePerHit = 25.0f;
	CurrentHealth = MaxHealth;
}

void ADestructibleStructure::TakeLivingDamage_Implementation()
{
	CurrentHealth -= DamagePerHit;

	if (CurrentHealth <= 0.0f)
	{
		OnStructureDestroyed.Broadcast(this);
		Destroy();
	}
}
