// If you're stealing this code its cooked, All code by HSun and Nkett CC 2026


#include "AProjectile.h"

#include "Components/SphereComponent.h"


// Sets default values
AAProjectile::AAProjectile()
{
	fired = false;
	PrimaryActorTick.bCanEverTick = true;
	Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
	Collision->InitSphereRadius(5.f);
	Collision->SetCollisionProfileName(TEXT("BlockAll")); // or your custom Projectile profile
	SetRootComponent(Collision);
	
	
	AActor* Shooter = GetInstigator();
	if (!Shooter) return;

	Collision->IgnoreActorWhenMoving(Shooter, true);
	if (UPrimitiveComponent* ShooterRoot = Cast<UPrimitiveComponent>(Shooter->GetRootComponent()))
	{
		ShooterRoot->IgnoreActorWhenMoving(this, true);
	}
	
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(RootComponent);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
}

void AAProjectile::InitBullet(const FVector & direction)
{
	_velocity = direction;
	fired = true;
}

// Called when the game starts or when spawned
void AAProjectile::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void AAProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (!fired) return;
	
	FHitResult hit; 
	
	_velocity.Z += GetWorld()->GetGravityZ() * _gravityScale * DeltaTime;
	
	SetActorLocation(GetActorLocation() + _velocity * DeltaTime, true, &hit);
	
	if (hit.bBlockingHit)
	{
		Destroy();
	}
}

