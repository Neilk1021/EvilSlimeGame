// Fill out your copyright notice in the Description page of Project Settings.


#include "AWeapon.h"

#include "AProjectile.h"

// Sets default values
AAWeapon::AAWeapon()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

void AAWeapon::SpawnBullet(const FVector & aimPoint)
{
	Charging = false;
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
		FVector dir = (aimPoint - spawn.GetLocation()).GetSafeNormal();
		float power = FMath::Lerp(MinFireSpeed, MaxFireSpeed, FMath::Clamp(TimeChargedUp / ChargeUpDuration, 0, 1));
		Projectile->InitBullet(dir * power);
		Projectile->FinishSpawning(spawn);
	}
	
	TimeChargedUp = 0;
}

void AAWeapon::StartCharge() {
	Charging = true;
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
	
	if (Charging){
		TimeChargedUp += DeltaTime;
	}
}

