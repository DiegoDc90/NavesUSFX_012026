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
	// sirve para crear un componente de malla est?tica, que es el que se va a mostrar en pantalla
	// el nombre entre comillas es el nombre que se le asigna al componente, y se puede usar para referenciarlo en otras partes del c?digo
	// es puntero porque es un componente que se va a crear en tiempo de ejecuci?n, y se va a asignar a la variable MallaEnemigo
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
	// sirve para almacenar las coordenadas de los puntos a los que la nave enemiga se va a mover, y se puede agregar o quitar puntos según sea necesario
	TArray<FVector> PuntosRuta;

	// Declarar el índice del punto actual
	// sirve para saber a qué punto del arreglo de puntos de ruta queremos ir, y se va a ir actualizando cada vez que lleguemos a un punto
	int32 IndicePuntoActual = 0;

	// Declarar la tolerancia y velocidad si no existen
	// tolerancia: distancia mínima para considerar que llegamos al punto
	// tolerancia sirve para evitar que la nave oscile alrededor del punto sin llegar a él, lo que puede causar problemas de rendimiento y comportamiento errático
	// velocidad: qué tan rápido se mueve la nave hacia el punto
	// estas variables pueden ser ajustadas para mejorar el comportamiento de la nave, por ejemplo, aumentando la tolerancia para que la nave no intente llegar exactamente al punto, o aumentando la velocidad para que la nave se mueva más rápido
	float Tolerancia = 10.0f;
	float Velocidad = 200.0f;
public:
	UPROPERTY()
	FVector DireccionActual; // Declarar la variable para almacenar la dirección de movimiento, lo que nos permitirá mover la nave enemiga hacia el punto de ruta actual de manera más fácil y eficiente
};
