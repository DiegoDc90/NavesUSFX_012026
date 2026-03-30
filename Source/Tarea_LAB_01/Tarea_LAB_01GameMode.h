// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
// Incluimos el header de la clase AEnemigo para poder usarla en nuestro GameMode, 
// lo que nos permitirá crear y controlar las naves enemigas en el juego
#include "Enemigo.h" 
#include "Tarea_LAB_01GameMode.generated.h"

UCLASS(MinimalAPI)
class ATarea_LAB_01GameMode : public AGameModeBase
{
	GENERATED_BODY()


public:
	ATarea_LAB_01GameMode();
public:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

public:
	UPROPERTY()
	TArray<AEnemigo*> Cuadrilla1; // Declarar un arreglo para almacenar las naves enemigas, lo que nos permitirá controlarlas más fácilmente, por ejemplo, para moverlas o destruirlas cuando sea necesario
	UPROPERTY()
	TArray<AEnemigo*> Cuadrilla2; // Declarar un segundo arreglo para almacenar otra cuadrilla de naves enemigas, lo que nos permitirá tener más variedad en el juego y controlar cada cuadrilla por separado si es necesario
	
	FTimerHandle TiempoDesaparecer;
	//
	void GenerarCuadrilla1();
	void GenerarCuadrilla2();
	void EliminarCuadrilla1();
	void EliminarCuadrilla2();
	// La función MoverCuadrilla se encargará de mover todas las naves enemigas de una cuadrilla en una dirección específica, lo que nos permitirá crear patrones de movimiento para las naves enemigas y hacer el juego más dinámico e interesante
	void MoverCuadrillaConRebote(const TArray<AEnemigo*>& LaCuadrilla, float Velocidad, float DeltaTime);
	// La función EndPlay se encargará de limpiar cualquier recurso o referencia que hayamos creado durante el juego, lo que nos permitirá evitar problemas de memoria o referencias colgantes cuando el juego termine o se reinicie
	void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	// Límites del escenario (Ajusta estos valores según tu mapa)
	const float LimiteX_Max = 500.0f;
	const float LimiteX_Min = -500.0f;
	const float LimiteY_Max = 500.0f;
	const float LimiteY_Min = -500.0f;
};



