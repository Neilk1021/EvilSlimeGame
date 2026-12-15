// Fill out your copyright notice in the Description page of Project Settings.


#include "AWeapon.h"

#include "AProjectile.h"

// Sets default values
AAWeapon::AAWeapon()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

void AAWeapon::SpawnBullet()
{
	const FTransform spawn (GetActorRotation(), GetActorLocation());
	AAProjectile* Projectile = GetWorld()->SpawnActorDeferred<AAProjectile>(
	ProjectileClass,
	spawn,
	this,
	GetInstigator(),
	ESpawnActorCollisionHandlingMethod::AlwaysSpawn
	);
	
	if (Projectile)
	{
		Projectile->InitBullet(GetActorForwardVector() * 1000);
		Projectile->FinishSpawning(spawn);
	}
}

// Called when the game starts or when spawned
void AAWeapon::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AAWeapon::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	_timeSinceLastBullet += DeltaTime;
	if (_timePerBullet < _timeSinceLastBullet)
	{
		SpawnBullet();
		_timeSinceLastBullet = 0;
	}

}

