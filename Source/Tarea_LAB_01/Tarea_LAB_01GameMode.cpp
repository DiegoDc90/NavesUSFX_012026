// Copyright Epic Games, Inc. All Rights Reserved.

#include "Tarea_LAB_01GameMode.h"
#include "Tarea_LAB_01Pawn.h"
#include "Enemigo.h"
#include "TimerManager.h"
// INCLUDES DE LAS CLASES HIJAS (Asegúrate de que los nombres coincidan con tus archivos)
#include "EAAvion.h"
#include "EAHelicoptero.h"
#include "ETTanque.h"
#include "EABarco.h"
#include "Engine/World.h"


ATarea_LAB_01GameMode::ATarea_LAB_01GameMode()
{
	// set default pawn class to our character class
	DefaultPawnClass = ATarea_LAB_01Pawn::StaticClass();
	//necesitamos que el GameMode pueda ejecutar código cada frame, así que activamos el tick
	// Esto se hace a través de la estructura PrimaryActorTick
	// La propiedad bCanEverTick indica que este actor (en este caso, el GameMode) puede ejecutar código cada frame
	PrimaryActorTick.bCanEverTick = true;

}

void ATarea_LAB_01GameMode::BeginPlay()
{
	Super::BeginPlay();
	
	GenerarCuadrilla1();// 1. Generamos la primera cuadrilla
	// 2. Programamos que la primera cuadrilla desaparezca después de 15 segundos, lo que se hace a través del sistema de timers de Unreal Engine, utilizando la función SetTimer del TimerManager
	GetWorldTimerManager().SetTimer(TiempoDesaparecer, this, &ATarea_LAB_01GameMode::EliminarCuadrilla1, 10.0f, false);
	// Obtenemos una referencia al mundo del juego, lo que nos permitirá interactuar con él para generar enemigos, moverlos, etc.
	
	
}

void ATarea_LAB_01GameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	// Aquí puedes agregar lógica para mover las cuadrillas cada frame, si lo deseas
	// Por ejemplo, podrías llamar a MoverCuadrilla(Cuadrilla1, FVector(0.0f, 0.0f, -10.0f)) para mover la cuadrilla1 hacia abajo cada frame
	// Y MoverCuadrilla(Cuadrilla2, FVector(0.0f, 0.0f, 10.0f)) para mover la cuadrilla2 hacia arriba cada frame
	if (Cuadrilla1.Num() > 0) {
		MoverCuadrillaConRebote(Cuadrilla1,800.0f ,DeltaTime); // Mueve la cuadrilla1 hacia la derecha cada frame
	}
	else if (Cuadrilla2.Num() > 0) {
		MoverCuadrillaConRebote(Cuadrilla2, 1000.0f ,DeltaTime); // Mueve la cuadrilla2 hacia arriba cada frame
	}
	
}

void ATarea_LAB_01GameMode::GenerarCuadrilla1()
{
	// Aquí llenas la CuadrillaAlfa con Tanques, Barcos, etc.
	// ... código de SpawnActor ...
	// Cuadrilla1.Add(NuevoEnemigo);
	for (int32 i = 0; i < 20; i++)
	{	
		FVector Ubicacion(300.0f, i * 100.0f, 250.0f);
		FRotator Rotacion(0.0f, 0.0f, 0.0f);
		AEnemigo* NuevoEnemigo = nullptr;
		if (i % 2 == 0) {
			NuevoEnemigo = GetWorld()->SpawnActor<AEAAvion>(AEAAvion::StaticClass(), Ubicacion, Rotacion);
		
		}
		else {
			NuevoEnemigo = GetWorld()->SpawnActor<AEAHelicoptero>(AEAHelicoptero::StaticClass(), Ubicacion, Rotacion);
		}
		if (NuevoEnemigo) {
			// Le damos una dirección inicial aleatoria para que el rebote sea interesante
			NuevoEnemigo->DireccionActual = FVector(FMath::RandRange(-1.f, 1.f), FMath::RandRange(-1.f, 1.f), 0.0f).GetSafeNormal();
			Cuadrilla1.Add(NuevoEnemigo); // Agregamos el nuevo enemigo a la lista Cuadrilla1
		}
	}
}

void ATarea_LAB_01GameMode::EliminarCuadrilla1()
{
	// Recorremos específicamente la lista Alfa
	for (AEnemigo* Enemigo : Cuadrilla1)
	{
		if (Enemigo) {
			Enemigo->Destroy(); // Los borramos del mundo
		}
	}
	Cuadrilla1.Empty(); // Limpiamos la lista

	// 3. SOLO cuando la 1 desaparece, llamamos a la 2
	GenerarCuadrilla2();
	GetWorldTimerManager().SetTimer(TiempoDesaparecer, this, &ATarea_LAB_01GameMode::EliminarCuadrilla2, 10.0f, false);
}

void ATarea_LAB_01GameMode::GenerarCuadrilla2()
{
	// Aquí llenas la CuadrillaBeta con Tanques, Barcos, etc.
	// ... código de SpawnActor ...
	// CuadrillaBeta.Add(NuevoEnemigo);
	for (int32 i = 0; i < 20; i++)
	{
		FVector Ubicacion(-300.0f, i * 100.0f, 250.0f);
		FRotator Rotacion(0.0f, 0.0f, 0.0f);
		AEnemigo* NuevoEnemigo = nullptr;
		if (i % 2 == 0) {
			 NuevoEnemigo = GetWorld()->SpawnActor<AETTanque>(AETTanque::StaticClass(), Ubicacion, Rotacion);
		
		}
		else {
			 NuevoEnemigo = GetWorld()->SpawnActor<AEABarco>(AEABarco::StaticClass(), Ubicacion, Rotacion);
		}
		if (NuevoEnemigo) {
			// Le damos una dirección inicial aleatoria para que el rebote sea interesante
			NuevoEnemigo->DireccionActual = FVector(FMath::RandRange(-1.f, 1.f), FMath::RandRange(-1.f, 1.f), 0.0f).GetSafeNormal();
			Cuadrilla2.Add(NuevoEnemigo); // Agregamos el nuevo enemigo a la lista Cuadrilla2
		}
	}
}

void ATarea_LAB_01GameMode::EliminarCuadrilla2()
{
	// Recorremos específicamente la lista Alfa
	for (AEnemigo* Enemigo : Cuadrilla2)
	{
		if (Enemigo) {
			Enemigo->Destroy(); // Los borramos del mundo
		}
	}
	Cuadrilla2.Empty(); // Limpiamos la lista

	// 3. SOLO cuando la 1 desaparece, llamamos a la 2
	GenerarCuadrilla1();
	GetWorldTimerManager().SetTimer(TiempoDesaparecer, this, &ATarea_LAB_01GameMode::EliminarCuadrilla1, 10.0f, false);
}
	
void ATarea_LAB_01GameMode::MoverCuadrillaConRebote(const TArray<AEnemigo*>& LaCuadrilla, float Velocidad, float DeltaTime)
{

	for (AEnemigo* Enemigo : LaCuadrilla)
	{
		if (IsValid(Enemigo))
		{
			FVector PosActual = Enemigo->GetActorLocation();
			// El movimiento depende de la "DireccionActual" que vive en cada Enemigo
			FVector NuevaPos = PosActual + (Enemigo->DireccionActual * Velocidad * DeltaTime);

			// REBOTE EN EJE X
			if (NuevaPos.X >= LimiteX_Max || NuevaPos.X <= LimiteX_Min)
			{
				Enemigo->DireccionActual.X *= -1.0f;
				NuevaPos.X = PosActual.X + (Enemigo->DireccionActual.X * Velocidad * DeltaTime);
			}

			// REBOTE EN EJE Y
			if (NuevaPos.Y >= LimiteY_Max || NuevaPos.Y <= LimiteY_Min)
			{
				Enemigo->DireccionActual.Y *= -1.0f;
				NuevaPos.Y = PosActual.Y + (Enemigo->DireccionActual.Y * Velocidad * DeltaTime);
			}

			Enemigo->SetActorLocation(NuevaPos);
		}
	}



	/*
	for (AEnemigo* Enemigo : LaCuadrilla)
	{
		if (Enemigo) {
			FVector NuevaUbicacion = Enemigo->GetActorLocation() + Velocidad;
			Enemigo->SetActorLocation(NuevaUbicacion);
		}
	}
	*/
}

void ATarea_LAB_01GameMode::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	// Si el reloj sigue corriendo al cerrar el juego, lo apagamos por seguridad
	GetWorldTimerManager().ClearTimer(TiempoDesaparecer);
}

