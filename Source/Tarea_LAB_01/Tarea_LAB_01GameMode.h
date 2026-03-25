// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Tarea_LAB_01GameMode.generated.h"

UCLASS(MinimalAPI)
class ATarea_LAB_01GameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ATarea_LAB_01GameMode();
public:
	virtual void BeginPlay() override;
};



