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

	void GenerarCuadrilla1();
	void GenerarCuadrilla2();
	void EliminarCuadrilla1();
	void EliminarCuadrilla2();
	void MoverCuadrilla(const TArray<AEnemigo*>& LaCuadrilla, FVector Direccion);
	void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
};



