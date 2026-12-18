// If you're stealing this code its cooked, All code by HSun and Nkett CC 2026

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WeaponHolder.generated.h"


class UInputAction;
class AAWeapon;
class ACharacter;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class EVILFUCKINGSLIMEGAME_API UWeaponHolder : public UActorComponent
{
	GENERATED_BODY()
	
	UPROPERTY();
	TObjectPtr<AAWeapon> CurrentWeapon;
	
	UPROPERTY();
	TObjectPtr<APlayerController> PlayerController;

public:	
	// Sets default values for this component's properties
	UWeaponHolder();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	UInputAction* FireAction;
	
	UPROPERTY(EditDefaultsOnly, Category="Weapon")
	TSubclassOf<AAWeapon> defaultWeapon;
	
	UFUNCTION()
	void HandleBeginOverlap(AActor* OverlappedActor, AActor* OtherActor);
	
	UFUNCTION()
	void StartShooting();
	
	UFUNCTION()
	void Shoot();
	
	UFUNCTION()
	void LoadWeapon(AAWeapon * Weapon);

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

		
};
