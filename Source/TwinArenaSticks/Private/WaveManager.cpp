// Fill out your copyright notice in the Description page of Project Settings.


#include "WaveManager.h"
#include "TwinArenaSticksGameMode.h"  // GameMode
#include "CharacterAI/EnemyPawn.h"                // Nuestro EnemyPawn
//#include "AIControllerBase.h"         // Para Blackboard
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "NavigationSystem.h"
#include "Kismet/KismetMathLibrary.h"

AWaveManager::AWaveManager()
{
    PrimaryActorTick.bCanEverTick = false;  // No tick needed
}

void AWaveManager::BeginPlay()
{
    Super::BeginPlay();
    InitializeEnemyPool();  // Pre-spawn pool para perf
}

void AWaveManager::StartWaves(ATwinArenaSticksGameMode* InGameMode)
{
    if (!InGameMode) return;

    CurrentWaveNum = 0;
    bIsWaveActive = false;
    UE_LOG(LogTemp, Warning, TEXT("WaveManager: Starting Waves!"));

    // Primera wave después de 3s
    GetWorldTimerManager().SetTimer(InterWaveTimerHandle, this, &AWaveManager::NextWave, 3.0f, false);
}

void AWaveManager::NextWave()
{
    CurrentWaveNum++;
    if (CurrentWaveNum > 10) {  // GDD: 10 waves = Win
        UE_LOG(LogTemp, Warning, TEXT("WaveManager: All Waves Complete! WIN!"));
        // Broadcast win event si quieres
        return;
    }

    bIsWaveActive = true;
    EnemiesAlive = 0;
    ActiveEnemies.Empty();

    UE_LOG(LogTemp, Warning, TEXT("WaveManager: Starting Wave %d"), CurrentWaveNum);

    // Primera spawn delayed
    GetWorldTimerManager().SetTimer(SpawnDelayTimerHandle, this, &AWaveManager::SpawnWaveDelayed, 0.0f, false);
}

void AWaveManager::SpawnWaveDelayed()
{
    if (!WavesDataTable) {
        UE_LOG(LogTemp, Error, TEXT("WaveManager: No WavesDataTable! Crea uno en Content."));
        return;
    }

    FName RowName = FName(*FString::FromInt(CurrentWaveNum));
    if (const FWavesData* WaveData = WavesDataTable->FindRow<FWavesData>(RowName, TEXT("")))
    {
        // Delay entre spawns
        float TotalSpawnTime = WaveData->NumEnemies * WaveData->DelayBetweenSpawns;
        float FirstDelay = TotalSpawnTime * 0.1f;  // Staggered start

        GetWorldTimerManager().SetTimer(SpawnDelayTimerHandle, [this, WaveData]()
            {
                SpawnWave(WaveData);
            }, FirstDelay, false);
    }
}

void AWaveManager::SpawnWave(const FWavesData* WaveData)
{
    if (!WaveData || !WaveData->EnemyClass) return;

    for (int32 i = 0; i < WaveData->NumEnemies; i++)
    {
        // Get from pool or spawn new
        AEnemyPawn* Enemy = nullptr;
        if (EnemyPool.Num() > 0)
        {
            Enemy = EnemyPool.Pop();
            //Enemy->ResetEnemy();  // Custom func en EnemyPawn: revive, full HP
        }
        else
        {
            FVector SpawnLoc = GetRandomSpawnPoint();
            FRotator SpawnRot = FRotator::ZeroRotator;
            Enemy = GetWorld()->SpawnActor<AEnemyPawn>(WaveData->EnemyClass, SpawnLoc, SpawnRot);
        }

        if (Enemy)
        {
            ActiveEnemies.Add(Enemy);
            SetEnemyDifficulty(Enemy, CurrentWaveNum);
            Enemy->OnDeath.AddDynamic(this, &AWaveManager::OnEnemyDied);
            EnemiesAlive++;
        }
    }
}

void AWaveManager::OnEnemyDied(AActor* DeadEnemy)
{
    if (AEnemyPawn* EnemyPawn = Cast<AEnemyPawn>(DeadEnemy))
    {
        ActiveEnemies.Remove(EnemyPawn);
        EnemyPool.Add(EnemyPawn);
        EnemyPawn->OnDeath.RemoveDynamic(this, &AWaveManager::OnEnemyDied);  // Limpieza importante
        EnemyPawn->ResetEnemy();  // ← Llamamos al reset
    }

    EnemiesAlive--;

    if (EnemiesAlive <= 0)
    {
        bIsWaveActive = false;
        GetWorldTimerManager().SetTimer(InterWaveTimerHandle, this, &AWaveManager::NextWave, 10.0f, false);
    }
}

void AWaveManager::InitializeEnemyPool()
{
    // Pre-spawn 50 basic enemies (ajusta)
    for (int32 i = 0; i < 50; i++)
    {
        // Asume tienes BP o C++ EnemyClass default en Project Settings
        // Por ahora, spawn solo si tienes EnemyPawn listo; sino, on-demand
    }
}

FVector AWaveManager::GetRandomSpawnPoint() const
{
    // Arena bounds: ajusta a tu mapa UM_TopDownArena (ej: -2000 a 2000)
    float ArenaRadius = 1500.0f;
    float Angle = FMath::RandRange(0.0f, 360.0f);
    float Distance = FMath::RandRange(ArenaRadius * 0.8f, ArenaRadius);

    FVector SpawnPoint(
        FMath::Cos(Angle) * Distance,
        FMath::Sin(Angle) * Distance,
        100.0f  // Altura segura
    );

    // Offset random
    SpawnPoint += FVector(
        FMath::RandRange(-200.0f, 200.0f),
        FMath::RandRange(-200.0f, 200.0f),
        0.0f
    );

    return SpawnPoint;
}

void AWaveManager::SetEnemyDifficulty(AEnemyPawn* Enemy, int32 WaveNum)
{
    /*if (AAIControllerBase* AIController = Cast<AAIControllerBase>(Enemy->GetController()))
    {
        // Set Blackboard key para IA adaptativa (speed/HP scale)
        UBlackboardComponent* BB = AIController->GetBlackboardComponent();
        if (BB)
        {
            float DifficultyMultiplier = 1.0f + (WaveNum * 0.1f);  // +10% por wave
            BB->SetValueAsFloat(TEXT("DifficultyMultiplier"), DifficultyMultiplier);
        }
    }*/
}

