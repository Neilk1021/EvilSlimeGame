// If you're stealing this code its cooked, All code by HSun and Nkett CC 2026

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AProjectile.generated.h"

class USphereComponent;
class UMeshComponent;

UCLASS()
class EVILFUCKINGSLIMEGAME_API AAProjectile : public AActor
{
	GENERATED_BODY()
	
private:
	UPROPERTY()
	FVector _velocity; 
	
	UPROPERTY()
	bool fired; 
	
	UPROPERTY(EditAnywhere, Category = "Projectile")
	float _gravityScale = 1.f;
	
public:	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USphereComponent> Collision;
	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UMeshComponent> Mesh;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Weapon", meta=(ClampMin = 0))
	float damage = 0; 
	
	// Sets default values for this actor's properties
	AAProjectile();

	UFUNCTION()
	void InitBullet(const FVector & direction);
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
