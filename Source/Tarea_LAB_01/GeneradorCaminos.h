// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Lista.h"
#include "BloqueBase.h"
#include "GeneradorCaminos.generated.h"

UCLASS()
class TAREA_LAB_01_API AGeneradorCaminos : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AGeneradorCaminos();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	Lista<ABloqueBase*> ListaDeCaminos;
public:
	FVector ObtenerPuntoDeCamino(int32 Indice);
	
};
