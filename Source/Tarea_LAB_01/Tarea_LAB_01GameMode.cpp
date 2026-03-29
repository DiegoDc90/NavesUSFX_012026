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
	// Esto se hace a través de la estructura PrimaryActorTick, que es parte de AActor, la clase base de AGameModeBase
	// La propiedad bCanEverTick indica que este actor (en este caso, el GameMode) puede ejecutar código cada frame
	// Si esta propiedad es false, el motor no llamará a la función Tick() de este actor, lo que puede mejorar el rendimiento si no se necesita
	// En nuestro caso, queremos que el GameMode ejecute código cada frame para controlar el comportamiento de las naves enemigas, así que la activamos
	// En resumen, esta línea de código es esencial para permitir que el GameMode ejecute lógica de juego cada frame, lo que es fundamental para el funcionamiento de nuestro juego
	// Sin esta línea, el GameMode no podría controlar el movimiento de las naves enemigas ni realizar otras tareas que requieran actualización constante
	// En conclusión, esta línea es crucial para el correcto funcionamiento de nuestro juego, ya que permite que el GameMode ejecute código cada frame y controle el comportamiento de las naves enemigas
	// En resumen, esta línea es esencial para permitir que el GameMode ejecute lógica de juego cada frame, lo que es fundamental para el funcionamiento de nuestro juego
	// Sin esta línea, el GameMode no podría controlar el movimiento de las naves enemigas ni realizar otras tareas que requieran actualización constante
	PrimaryActorTick.bCanEverTick = true;

}
void ATarea_LAB_01GameMode::BeginPlay()
{
	Super::BeginPlay();
	
	GenerarCuadrilla1();// 1. Generamos la primera cuadrilla
	// 2. Programamos que la primera cuadrilla desaparezca después de 15 segundos, lo que se hace a través del sistema de timers de Unreal Engine, utilizando la función SetTimer del TimerManager
	GetWorldTimerManager().SetTimer(TiempoDesaparecer, this, &ATarea_LAB_01GameMode::EliminarCuadrilla1, 15.0f, false);
	// Obtenemos una referencia al mundo del juego, lo que nos permitirá interactuar con él para generar enemigos, moverlos, etc.
	
	
}
void ATarea_LAB_01GameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	// Aquí puedes agregar lógica para mover las cuadrillas cada frame, si lo deseas
	// Por ejemplo, podrías llamar a MoverCuadrilla(Cuadrilla1, FVector(0.0f, 0.0f, -10.0f)) para mover la cuadrilla1 hacia abajo cada frame
	// Y MoverCuadrilla(Cuadrilla2, FVector(0.0f, 0.0f, 10.0f)) para mover la cuadrilla2 hacia arriba cada frame
	if (Cuadrilla1.Num() > 0) {
		MoverCuadrilla(Cuadrilla1, FVector(200.0f * DeltaTime, 0.0f, 0.0f)); // Mueve la cuadrilla1 hacia la derecha cada frame
	}
	else if (Cuadrilla2.Num() > 0) {
		MoverCuadrilla(Cuadrilla2, FVector(0.0f, 250.0f * DeltaTime, 0.0f)); // Mueve la cuadrilla2 hacia arriba cada frame
	}
	
}

void ATarea_LAB_01GameMode::GenerarCuadrilla1()
{
	// Aquí llenas la CuadrillaAlfa con Tanques, Barcos, etc.
	// ... código de SpawnActor ...
	// Cuadrilla1.Add(NuevoEnemigo);
	for (int32 i = 0; i < 20; i++)
	{
		FVector Ubicacion(500.0f, i * 150.0f, 250.0f);
		FRotator Rotacion(0.0f, 0.0f, 0.0f);
		AEnemigo* NuevoEnemigo = nullptr;
		if (i % 2 == 0) {
			NuevoEnemigo = GetWorld()->SpawnActor<AEAAvion>(AEAAvion::StaticClass(), Ubicacion, Rotacion);
		
		}
		else {
			NuevoEnemigo = GetWorld()->SpawnActor<AEAHelicoptero>(AEAHelicoptero::StaticClass(), Ubicacion, Rotacion);
		}
		if (NuevoEnemigo) {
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
	



void ATarea_LAB_01GameMode::GenerarCuadrilla2()
{
	// Aquí llenas la CuadrillaBeta con Tanques, Barcos, etc.
	// ... código de SpawnActor ...
	// CuadrillaBeta.Add(NuevoEnemigo);
	for (int32 i = 0; i < 20; i++)
	{
		FVector Ubicacion(-500.0f, i * 150.0f, 250.0f);
		FRotator Rotacion(0.0f, 0.0f, 0.0f);
		AEnemigo* NuevoEnemigo = nullptr;
		if (i % 2 == 0) {
			 NuevoEnemigo = GetWorld()->SpawnActor<AETTanque>(AETTanque::StaticClass(), Ubicacion, Rotacion);
		
		}
		else {
			 NuevoEnemigo = GetWorld()->SpawnActor<AEABarco>(AEABarco::StaticClass(), Ubicacion, Rotacion);
		}
		if (NuevoEnemigo) {
			Cuadrilla2.Add(NuevoEnemigo); // Agregamos el nuevo enemigo a la lista Cuadrilla2
		}
	}
}
void ATarea_LAB_01GameMode::MoverCuadrilla(const TArray<AEnemigo*>& LaCuadrilla, FVector Direccion)
{
	for (AEnemigo* Enemigo : LaCuadrilla)
	{
		if (Enemigo) {
			FVector NuevaUbicacion = Enemigo->GetActorLocation() + Direccion;
			Enemigo->SetActorLocation(NuevaUbicacion);
		}
	}
}

void ATarea_LAB_01GameMode::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	// Si el reloj sigue corriendo al cerrar el juego, lo apagamos por seguridad
	GetWorldTimerManager().ClearTimer(TiempoDesaparecer);
}

