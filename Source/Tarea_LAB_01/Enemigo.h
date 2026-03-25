// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Enemigo.generated.h"

UCLASS()
class TAREA_LAB_01_API AEnemigo : public APawn
{
	GENERATED_BODY()


public:
	// Sets default values for this pawn's properties
	AEnemigo();

	UPROPERTY(VisibleAnywhere);
	UStaticMeshComponent* MallaEnemigo;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

private:
	// Declarar el arreglo de puntos de ruta
	TArray<FVector> PuntosRuta;

	// Declarar el índice del punto actual
	int32 IndicePuntoActual = 0;

	// Declarar la tolerancia y velocidad si no existen
	float Tolerancia = 10.0f;
	float Velocidad = 200.0f;
};
