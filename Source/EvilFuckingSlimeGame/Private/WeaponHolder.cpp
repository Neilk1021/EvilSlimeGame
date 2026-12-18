// If you're stealing this code its cooked, All code by HSun and Nkett CC 2026


#include "WeaponHolder.h"

#include "AWeapon.h"
#include "EnhancedInputComponent.h"

#include "GameFramework/Character.h"
#include "InputAction.h"

// Sets default values for this component's properties
UWeaponHolder::UWeaponHolder()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}

void UWeaponHolder::HandleBeginOverlap(AActor* OverlappedActor, AActor* OtherActor)
{
	if (AAWeapon * Weapon = Cast<AAWeapon>(OtherActor))
	{
		//UE_LOG(LogTemp, Warning, TEXT("Overlapped a weapon!"));
	}
}

void UWeaponHolder::StartShooting()
{
	if (CurrentWeapon == nullptr || !IsValid(CurrentWeapon)){
		return;
	}
	
	CurrentWeapon->StartCharge();
	CurrentWeapon->SpawnBullet();
}

void UWeaponHolder::Shoot()
{
	if (CurrentWeapon == nullptr || !IsValid(CurrentWeapon)){
		return;
	}
	
	if (PlayerController)
	{
		FVector CamLoc; FRotator CamRot;
		PlayerController->GetPlayerViewPoint(CamLoc, CamRot);	
		
		const FVector TraceEnd = CamLoc + CamRot.Vector() * 10000.f;
		FHitResult Hit;
		FCollisionQueryParams Q;
		Q.AddIgnoredActor(GetOwner<APawn>());
		Q.AddIgnoredActor(CurrentWeapon);

		const FVector AimPoint = GetWorld()->LineTraceSingleByChannel(Hit, CamLoc, TraceEnd, ECC_Visibility, Q)
			? Hit.ImpactPoint
			: TraceEnd;
		
		CurrentWeapon->FireBullet(AimPoint);
	}
}

void UWeaponHolder::LoadWeapon(AAWeapon* Weapon)
{
	if (Weapon == nullptr || CurrentWeapon == Weapon) return;
	if (!IsValid(Weapon)) return;
	
	ACharacter * Character = Cast<ACharacter>(GetOwner());
	if (!Character)
	{
		UE_LOG(LogTemp, Warning, TEXT("Tried to load weapon on non character"));
		return;
	}
	
	if (CurrentWeapon){
		CurrentWeapon->Destroy();
	}
	
	USceneComponent* AttachMesh =
		Character->FindComponentByTag<USceneComponent>(TEXT("WeaponCamSocket"));
	
	if (AttachMesh == nullptr) UE_LOG(LogTemp, Warning, TEXT("Can't find that boss"));
	
	CurrentWeapon = Weapon;
	CurrentWeapon->AttachToComponent(
		AttachMesh, 
		FAttachmentTransformRules::SnapToTargetNotIncludingScale, 
		TEXT("WeaponCamSocket")
		);
	
	CurrentWeapon->SetActorRelativeLocation(FVector::ZeroVector);
	
	CurrentWeapon->SetActorEnableCollision(false);
	CurrentWeapon->SetOwner(Character);
	CurrentWeapon->SetInstigator(Character);	
}


void UWeaponHolder::BeginPlay()
{
	Super::BeginPlay();

	AActor* Owner = GetOwner();
	Owner->OnActorBeginOverlap.AddDynamic(this, &UWeaponHolder::HandleBeginOverlap);

	if (!ensureMsgf(defaultWeapon, TEXT("WeaponHolder on %s has no DefaultWeapon set"), *Owner->GetName()))
		return;

	FActorSpawnParameters Params;
	Params.Owner = Owner;
	Params.Instigator = Owner->GetInstigator();
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	AAWeapon* Weapon = GetWorld()->SpawnActor<AAWeapon>(defaultWeapon, Owner->GetActorTransform(), Params);
	LoadWeapon(Weapon);
	
	APawn* Pawn = GetOwner<APawn>();
	PlayerController = Pawn ? Cast<APlayerController>(Pawn->GetController()) : nullptr;
	if (PlayerController)
	{
		if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerController->InputComponent))
		{
			EIC->BindAction(FireAction, ETriggerEvent::Started, this, &UWeaponHolder::StartShooting);
			EIC->BindAction(FireAction, ETriggerEvent::Completed,   this, &UWeaponHolder::Shoot);
		}
	}
	

}


// Called every frame
void UWeaponHolder::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

