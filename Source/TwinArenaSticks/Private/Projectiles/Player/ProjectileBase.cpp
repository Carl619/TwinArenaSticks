// Fill out your copyright notice in the Description page of Project Settings.


#include "Projectiles/Player/ProjectileBase.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "CharacterAI/EnemyPawn.h"
#include "NiagaraFunctionLibrary.h"

AProjectileBase::AProjectileBase()
{
    CollisionComp = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
    RootComponent = CollisionComp;
    CollisionComp->InitSphereRadius(10.0f);
    CollisionComp->SetCollisionProfileName("Projectile");

    MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
    MeshComp->SetupAttachment(RootComponent);

    PrimaryActorTick.bCanEverTick = true;

    ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
    ProjectileMovement->bRotationFollowsVelocity = true;
    ProjectileMovement->ProjectileGravityScale = 0.0f;
    ProjectileMovement->InitialSpeed = 2000.0f;
    ProjectileMovement->MaxSpeed = 2000.0f;
}

void AProjectileBase::BeginPlay()
{
    Super::BeginPlay();
    CollisionComp->OnComponentHit.AddDynamic(this, &AProjectileBase::OnHit);
}

void AProjectileBase::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
    if (OtherActor && OtherActor != this && OtherActor->IsA<AEnemyPawn>())
    {
        UGameplayStatics::ApplyDamage(OtherActor, Damage, GetInstigatorController(), this, UDamageType::StaticClass());
    }

    if (ImpactNiagaraClass)
    {
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(
            GetWorld(),
            ImpactNiagaraClass,
            Hit.Location,
            Hit.Normal.Rotation(),
            FVector(1.0f),
            true, 
            true,              
            ENCPoolMethod::AutoRelease 
        );
    }

    Destroy(); 
}

// Called every frame
void AProjectileBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

