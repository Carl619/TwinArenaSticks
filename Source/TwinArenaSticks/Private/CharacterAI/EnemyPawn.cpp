// Fill out your copyright notice in the Description page of Project Settings.


#include "CharacterAI/EnemyPawn.h"
#include "Kismet/GameplayStatics.h"

AEnemyPawn::AEnemyPawn()
{
    PrimaryActorTick.bCanEverTick = true;
    CurrentHealth = MaxHealth;
}

void AEnemyPawn::BeginPlay()
{
    Super::BeginPlay();
    CurrentHealth = MaxHealth;
}

float AEnemyPawn::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
    if (CurrentHealth <= 0.0f) return 0.0f;

    float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

    if (ActualDamage > 0.0f)
    {
        CurrentHealth -= ActualDamage;

        if (CurrentHealth <= 0.0f)
        {
            // ¡Murió!
            OnDeath.Broadcast(this);  // ← Esto notifica al WaveManager
            // Por ahora destruimos, luego lo manejamos con pooling
            Destroy();
        }
    }

    return ActualDamage;
}

void AEnemyPawn::ResetEnemy()
{
    CurrentHealth = MaxHealth;
    // Aquí puedes resetear posición, rotación, estado de IA, etc.
    SetActorHiddenInGame(false);
    SetActorEnableCollision(true);
    // Si tienes mesh o componentes, reactívalos
}