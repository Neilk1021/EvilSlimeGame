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
	UPROPERTY()
	bool Charging; 
	
	UPROPERTY()
	float TimeChargedUp;
	
	UPROPERTY()
	TObjectPtr<AAProjectile> Projectile;
	
	UPROPERTY()
	TObjectPtr<USceneComponent> ProjectileSocket;

public:	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Projectile", meta=(ClampMin=0))
	float MaxFireSpeed = 1000;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Projectile", meta=(ClampMin=0))
	float MinFireSpeed = 1;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Projectile", meta=(ClampMin=0))
	float ChargeUpDuration = 1;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Projectile")
	TSubclassOf<AAProjectile> ProjectileClass;
	
	UPROPERTY(EditAnywhere, Category="Charge") 
	TObjectPtr<UCurveFloat> PullCurve;
	
	AAWeapon();
	
	UFUNCTION()
	void FireBullet(const FVector & aimPoint);

	UFUNCTION()
	void SpawnBullet(); 
	
	UFUNCTION()
	void StartCharge();
	
	UFUNCTION()
	float GetChargePower();
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
