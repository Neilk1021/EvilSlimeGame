// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AWeapon.generated.h"

class AAProjectile;

UCLASS()
class EVILFUCKINGSLIMEGAME_API AAWeapon : public AActor
{
	GENERATED_BODY()
	
private:
	float _timeSinceLastBullet = 0; 
	float _timePerBullet = 1;
	
public:	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Projectile")
	TSubclassOf<AAProjectile> ProjectileClass;
	
	// Sets default values for this actor's properties
	AAWeapon();
	
	
	UFUNCTION()
	void SpawnBullet();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
