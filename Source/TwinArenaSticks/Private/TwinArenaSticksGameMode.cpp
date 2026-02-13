// Copyright Epic Games, Inc. All Rights Reserved.

#include "TwinArenaSticksGameMode.h"
#include "TwinArenaSticksCharacter.h"
#include "WaveManager.h"

ATwinArenaSticksGameMode::ATwinArenaSticksGameMode()
{
	DefaultPawnClass = ATwinArenaSticksCharacter::StaticClass();
}

void ATwinArenaSticksGameMode::BeginPlay() {
    Super::BeginPlay();
    WaveManager = GetWorld()->SpawnActor<AWaveManager>(AWaveManager::StaticClass());
    if (WaveManager) {
        WaveManager->StartWaves(this);  // Callback para GameMode
    }
}