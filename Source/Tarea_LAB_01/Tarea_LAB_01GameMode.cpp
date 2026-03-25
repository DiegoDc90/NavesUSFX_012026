// Copyright Epic Games, Inc. All Rights Reserved.

#include "Tarea_LAB_01GameMode.h"
#include "Tarea_LAB_01Pawn.h"
#include "Enemigo.h"
#include "Engine/World.h"

ATarea_LAB_01GameMode::ATarea_LAB_01GameMode()
{
	// set default pawn class to our character class
	DefaultPawnClass = ATarea_LAB_01Pawn::StaticClass();
	PrimaryActorTick.bCanEverTick = true;	
}
void ATarea_LAB_01GameMode::BeginPlay()
{
	Super::BeginPlay();
	
	UWorld* const World = GetWorld();

	if (World)
	{
		// Spawn en una posición visible (X=500, Y=0, Z=200)
		
		FVector Ubicacion(500.0f, 150.0f, 250.0f);
		FRotator Rotacion(0.0f, 0.0f, 0.0f);

		World->SpawnActor<AEnemigo>(AEnemigo::StaticClass(), Ubicacion, Rotacion);

		UE_LOG(LogTemp, Warning, TEXT("Nave de la USFX spawneada correctamente"));
		
		// Esto crea 20 naves automáticamente en fila
		/*
		for (int i = 0; i < 20; i++)
		{
			// Posición: Se van moviendo 150 unidades en el eje Y para no chocar
			FVector Ubicacion(500.0f, i * 150.0f, 250.0f);
			FRotator Rotacion(0.0f, 0.0f, 0.0f);

			// LA ORDEN MÁGICA:
			World->SpawnActor<AEnemigo>(AEnemigo::StaticClass(), Ubicacion, Rotacion);
		}
		UE_LOG(LogTemp, Warning, TEXT("¡Se han spawneado 20 naves automáticamente!"));
		*/
	}
}
