// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TwinArenaSticksGameMode.generated.h"

class AWaveManager;
/**
 *  Simple Game Mode for a top-down perspective game
 *  Sets the default gameplay framework classes
 *  Check the Blueprint derived class for the set values
 */
UCLASS(abstract)
class ATwinArenaSticksGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:

	/** Constructor */
	ATwinArenaSticksGameMode();

	void BeginPlay();
protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Waves")
	class AWaveManager* WaveManager;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game")
	int32 CurrentWave = 0;
};



