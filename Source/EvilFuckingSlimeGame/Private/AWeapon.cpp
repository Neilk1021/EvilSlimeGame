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
	Projectile = GetWorld()->SpawnActorDeferred<AAProjectile>(
	ProjectileClass,
	spawn,
	this,
	GetInstigator(),
	ESpawnActorCollisionHandlingMethod::AlwaysSpawn
	);
	
	Projectile->FinishSpawning(spawn);
	Projectile->AttachToComponent(ProjectileSocket, FAttachmentTransformRules::KeepWorldTransform);
	Projectile->SetActorRelativeLocation(FVector::ZeroVector);
}

void AAWeapon::FireBullet(const FVector & aimPoint)
{
	Charging = false;
	const FTransform spawn (GetActorRotation(), GetActorLocation());
	
	if (Projectile)
	{
		FVector dir = (aimPoint - spawn.GetLocation()).GetSafeNormal();
		Projectile->InitBullet(dir * FMath::Lerp(MinFireSpeed, MaxFireSpeed, GetChargePower()));
	}
	
	Projectile->DetachFromActor(FDetachmentTransformRules::KeepWorldTransform);
	Projectile = nullptr;
	TimeChargedUp = 0;
}

void AAWeapon::StartCharge() {
	Charging = true;
}

float AAWeapon::GetChargePower()
{
	return FMath::Clamp(TimeChargedUp / ChargeUpDuration, 0, 1);
}

// Called when the game starts or when spawned
void AAWeapon::BeginPlay()
{
	Super::BeginPlay();
	ProjectileSocket = FindComponentByTag<USceneComponent>(TEXT("SpawnSocket"));
}

// Called every frame
void AAWeapon::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (Charging){
		TimeChargedUp += DeltaTime;
		float t = GetChargePower();
		if (PullCurve) t = PullCurve->GetFloatValue(t);
		ProjectileSocket->SetRelativeLocation(FMath::Lerp(FVector::ZeroVector, FVector::BackwardVector * 50, t));
	}
}

