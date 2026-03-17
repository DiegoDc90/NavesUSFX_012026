// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Enemigo.generated.h"

class UStaticMeshComponent;

UCLASS()
class NAVESLAB01USFX_API AEnemigo : public AActor
{
	GENERATED_BODY()

public:
	// Constructor
	AEnemigo();

	// Componentes
	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* MallaEnemigo;

	// Configuración de movimiento base
	float VelocidadMovimiento = 500.0f;
	FVector WorldLimitesMin = FVector(-1000, -1000, 0);
	FVector WorldLimitesMax = FVector(1000, 1000, 0);

	// --- LÓGICA DE ÓRBITA Y FORMACIÓN ---
	float RadioOrbitaActual = 0.0f;
	float VelocidadOrbita = 2.0f;
	float TiempoAcumulado = 0.0f;

	// Radios para las diferentes fases (Sistema Solar vs Línea)
	float RadioSistemaSolar = 600.0f;
	float RadioEnFila = 50.0f;

	// Estado controlado por el GameMode
	bool bMovimientoAutonomo = false;
	FVector PosicionDestinoGameMode;

private:
	// Lógica de patrullaje (Movimiento Autónomo)
	TArray<FVector> PuntosRuta;
	int32 IndicePuntoRutaActual = 0;
	FVector PosicionInicial;
	float Tolerancia = 50.0f;

protected:
	// Llamado al iniciar el juego
	virtual void BeginPlay() override;

public:
	// Llamado en cada frame
	virtual void Tick(float DeltaTime) override;
};