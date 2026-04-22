// Copyright Rohit VFS 2023-2024


#include "Predator.h"
#include "Alien.h"
#include "Components/SphereComponent.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"

APredator::APredator()
{
	CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("PredatorCollision"));
	SetRootComponent(CollisionSphere);
	CollisionSphere->SetSphereRadius(80.0f);
	CollisionSphere->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	CollisionSphere->SetCollisionProfileName(TEXT("Pawn"));
	CollisionSphere->SetNotifyRigidBodyCollision(false);

	HitThresholdToFire = 3;
	FireRange = 2500.0f;
	CurrentHitCount = 0;
}

void APredator::TakeLivingDamage_Implementation()
{
	if (HitThresholdToFire <= 0)
	{
		HitThresholdToFire = 1;
	}

	CurrentHitCount++;

	if (CurrentHitCount >= HitThresholdToFire)
	{
		CurrentHitCount = 0;
		FireAtNearestAlien();
	}
}

void APredator::FireAtNearestAlien()
{
	if (GetWorld() == nullptr)
	{
		return;
	}

	TArray<AActor*> FoundAliens;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AAlien::StaticClass(), FoundAliens);

	AActor* NearestAlien = nullptr;
	float BestDistanceSq = FireRange * FireRange;

	for (AActor* AlienActor : FoundAliens)
	{
		if (AlienActor == nullptr)
		{
			continue;
		}

		const float DistanceSq = FVector::DistSquared(GetActorLocation(), AlienActor->GetActorLocation());
		if (DistanceSq <= BestDistanceSq)
		{
			BestDistanceSq = DistanceSq;
			NearestAlien = AlienActor;
		}
	}

	if (NearestAlien != nullptr)
	{
		if (AAlien* AlienToDestroy = Cast<AAlien>(NearestAlien))
		{
			OnPredatorFired.Broadcast(AlienToDestroy);
			AlienToDestroy->Destroy();
			if (GEngine != nullptr)
			{
				GEngine->AddOnScreenDebugMessage(INDEX_NONE, 1.5f, FColor::Cyan, TEXT("Predator fired at Alien"));
			}
		}
	}
}

int32 APredator::GetCurrentHitCount() const
{
	return CurrentHitCount;
}

void APredator::HandleStructureDestroyed(AActor* DestroyedStructure)
{
	if (DestroyedStructure == nullptr || GEngine == nullptr)
	{
		return;
	}

	GEngine->AddOnScreenDebugMessage(INDEX_NONE, 2.0f, FColor::Orange, TEXT("Predator noticed a structure was destroyed."));
}
