// Fill out your copyright notice in the Description page of Project Settings.


#include "GeneradorCaminos.h"
#include "Engine/World.h"


// Sets default values
AGeneradorCaminos::AGeneradorCaminos()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AGeneradorCaminos::BeginPlay()
{
	Super::BeginPlay();
	
	UWorld* const World = GetWorld();
	if (World)
	{
		// Vamos a crear un camino de 10 bloques
		for (int i = 0; i < 10; i++)
		{
			// 1. Calculamos la posición: Se mueven 150 unidades en X por cada iteración
			FVector Ubicacion(i * 150.0f, 0.0f, 0.0f);
			FRotator Rotacion(0.0f, 0.0f, 0.0f);

			// 2. SPAWN PURO C++: Instanciamos el bloque en el mundo
			ABloqueBase* NuevoBloque = World->SpawnActor<ABloqueBase>(ABloqueBase::StaticClass(), Ubicacion, Rotacion);

			// 3. INTEGRACIÓN CON TU ESTRUCTURA DE DATOS
			if (NuevoBloque)
			{
				ListaDeCaminos.insertarFinal(NuevoBloque);
			}
		}

		// Imprimimos en la consola para confirmar que tu template funcionó
		UE_LOG(LogTemp, Warning, TEXT("Camino generado. Total de bloques en la lista enlazada: %d"), ListaDeCaminos.getTamano());
	}
	
}

// Called every frame
void AGeneradorCaminos::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

FVector AGeneradorCaminos::ObtenerPuntoDeCamino(int32 Indice)
{
	if (Indice < 0 || ListaDeCaminos.estaVacia()) return FVector::ZeroVector;

	Nodo<ABloqueBase*>* aux = ListaDeCaminos.getCabeza();
	int cont = 0;

	while (aux != nullptr) {
		if (cont == Indice) {
			// USAR IsValid es mucho más seguro en Unreal
			if (IsValid(aux->dato)) {
				return aux->dato->GetActorLocation();
			}
			return FVector::ZeroVector; // Si el bloque murió, devolvemos cero
		}
		aux = aux->siguiente;
		cont++;
	}
	return FVector::ZeroVector;
}
