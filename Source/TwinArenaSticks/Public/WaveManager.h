// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/DataTable.h"
//#include "Components/TimerManager.h"
#include "CharacterAI/EnemyPawn.h"
#include "WaveManager.generated.h"

// Forward declare our classes (no circular includes)
class AYourProjectGameModeBase;
class AAIControllerBase;

// Struct for DataTable rows (tunable in Editor)
USTRUCT(BlueprintType)
struct FWavesData : public FTableRowBase
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wave Config")
    int32 NumEnemies = 5;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wave Config")
    TSubclassOf<AEnemyPawn> EnemyClass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wave Config", meta = (ClampMin = "0.0"))
    float DelayBetweenSpawns = 0.5f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wave Config")
    float InterWaveDelay = 10.0f;
};

UCLASS()
class TWINARENASTICKS_API AWaveManager : public AActor
{
    GENERATED_BODY()

public:
    AWaveManager();

    UFUNCTION(BlueprintCallable, Category = "Waves")
    void StartWaves(ATwinArenaSticksGameMode* InGameMode);

    UFUNCTION(BlueprintCallable, Category = "Waves")
    void NextWave();

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Waves")
    UDataTable* WavesDataTable;  // Crea en Editor: New DataTable > Row Struct FWavesData

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Waves")
    TArray<AEnemyPawn*> ActiveEnemies;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Waves")
    TArray<AEnemyPawn*> EnemyPool;  // Pool para perf (pre-spawn 50)

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Waves")
    int32 CurrentWaveNum = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Waves")
    int32 EnemiesAlive = 0;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Waves")
    bool bIsWaveActive = false;

    // Delegate para enemy deaths (bind en spawn)
    DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEnemyDied, AActor*, DeadEnemy);
    UPROPERTY(BlueprintAssignable, Category = "Waves")
    FOnEnemyDied OnEnemyDiedEvent;

    // Timers
    FTimerHandle InterWaveTimerHandle;
    FTimerHandle SpawnDelayTimerHandle;

    UFUNCTION()
    void SpawnWaveDelayed();

    UFUNCTION()
    void OnEnemyDied(AActor* DeadEnemy);

    UFUNCTION()
    void InitializeEnemyPool();

    // Custom: Spawn points en edges de arena (ajusta bounds)
    FVector GetRandomSpawnPoint() const;

    // Scaling IA via Blackboard (para difficulty)
    void SetEnemyDifficulty(AEnemyPawn* Enemy, int32 WaveNum);

public:
    // Getters para UI/GameMode
    UFUNCTION(BlueprintCallable, Category = "Waves")
    int32 GetCurrentWave() const { return CurrentWaveNum; }

    UFUNCTION(BlueprintCallable, Category = "Waves")
    bool IsWaveClear() const { return EnemiesAlive <= 0 && bIsWaveActive; }

    void SpawnWave(const FWavesData* WaveData);
};