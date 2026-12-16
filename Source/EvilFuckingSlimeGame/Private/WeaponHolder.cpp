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

void UWeaponHolder::Shoot()
{
	if (CurrentWeapon == nullptr || !IsValid(CurrentWeapon)){
		return;
	}
	
	CurrentWeapon->SpawnBullet(GetOwner()->GetActorForwardVector());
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
	
	USkeletalMeshComponent* AttachMesh =
		Character->FindComponentByTag<USkeletalMeshComponent>(TEXT("FirstPerson"));
	
	if (!AttachMesh) UE_LOG(LogTemp, Error, TEXT("Cannot find that shit boss"));
	
	if (!AttachMesh) AttachMesh = Character->GetMesh(); 	
	
	CurrentWeapon = Weapon;
	CurrentWeapon->AttachToComponent(
		AttachMesh, 
		FAttachmentTransformRules::SnapToTargetNotIncludingScale, 
		TEXT("WeaponSocket")
		);
	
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
	APlayerController* player = Pawn ? Cast<APlayerController>(Pawn->GetController()) : nullptr;
	if (player)
	{
		if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(player->InputComponent))
		{
			EIC->BindAction(FireAction, ETriggerEvent::Started,   this, &UWeaponHolder::Shoot);
		}
	}
	

}


// Called every frame
void UWeaponHolder::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

