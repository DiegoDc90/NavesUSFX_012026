// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "NavesLAB01USFXGameMode.generated.h"

// Forward declarations (mejora el tiempo de compilación)
class AEnemigo;
class APawn;

UCLASS(MinimalAPI)
class ANavesLAB01USFXGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ANavesLAB01USFXGameMode();

	// --- 1. MÁQUINA DE ESTADOS ---
	// Definimos los 3 estados que pide tu tarea
	enum EEstadoFormacion { Circulo, Linea };
	EEstadoFormacion EstadoActual = EEstadoFormacion::Circulo;// rotamos entre uno y el otro

	// Función para cambiar de estado cada 5 segundos
	void AlternarEstado();

	// --- 2. CICLO DE VIDA ---
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	// --- 3. VARIABLES DE CONTROL ---
	UPROPERTY()
	TArray<AEnemigo*> AEnemigos; // Contenedor de las 20 naves

	FTimerHandle TimerFormacion; // Manejador del tiempo (5s)

	UPROPERTY()
	APawn* PlayerPawn; // Referencia al jugador

	float IntervaloFormacion = 5.0f;
	float EspaciadoVertical = 100.0f;
};