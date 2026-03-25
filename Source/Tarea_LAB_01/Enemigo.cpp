// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemigo.h"

#include "Components/StaticMeshComponent.h" 
#include "UObject/ConstructorHelpers.h"

// Sets default values
AEnemigo::AEnemigo()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	MallaEnemigo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaEnemigo"));
	RootComponent = MallaEnemigo;
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Malla(TEXT("StaticMesh'/Game/TwinStick/Meshes/TwinStickUFO.TwinStickUFO'"));
	if (Malla.Succeeded())
	{
		MallaEnemigo->SetStaticMesh(Malla.Object);
	}
}

// Called when the game starts or when spawned
void AEnemigo::BeginPlay()
{
	Super::BeginPlay();
	/*Agregamos puntos con estriutura FVector(X, Y, Z),
	damos los valores en 3 dimensiones, pero como solo queremos
	que se mueva sin elevacion, Z siempre es 0*/
	PuntosRuta.Add(FVector(1000.0f, 0.0f, 250.0f));
	PuntosRuta.Add(FVector(1000.0f, 1000.0f, 250.0f));
	PuntosRuta.Add(FVector(0.0f, 1000.0f, 250.0f));
	PuntosRuta.Add(FVector(0.0f, 0.0f, 250.0f));
}

// Called every frame
void AEnemigo::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	// 1. Verificamos que el arreglo no esté vacío para evitar errores de memoria
	if (PuntosRuta.Num() == 0) return;

	// 2. Obtenemos nuestra posición actual y el punto al que queremos ir
	FVector UbicacionActual = GetActorLocation();
	FVector PuntoDestino = PuntosRuta[IndicePuntoActual];

	// 3. Calculamos el vector dirección (Matemáticas: Destino - Origen)
	FVector Direccion = PuntoDestino - UbicacionActual;

	// 4. Calculamos la distancia que nos falta recorrer
	float DistanciaFaltante = Direccion.Size();

	// 5. ¿Ya llegamos al punto? (Usamos la tolerancia)
	if (DistanciaFaltante < Tolerancia)
	{
		// Si llegamos, pasamos al siguiente punto
		// El símbolo '%' (módulo) hace que al llegar al último punto, vuelva al 0
		IndicePuntoActual = (IndicePuntoActual + 1) % PuntosRuta.Num();

		UE_LOG(LogTemp, Warning, TEXT("Nave llegó al punto. Siguiente: %d"), IndicePuntoActual);
	}
	else
	{
		// 6. Si no hemos llegado, nos movemos
		// Normalizamos la dirección (hacemos que su tamaño sea 1)
		FVector DireccionNormalizada = Direccion.GetSafeNormal();

		// Calculamos el nuevo paso: Direccion * Velocidad * Tiempo
		FVector NuevaPosicion = UbicacionActual + (DireccionNormalizada * Velocidad * DeltaTime);

		// Aplicamos el movimiento
		SetActorLocation(NuevaPosicion);

		// 7. OPCIONAL: Hacer que la nave mire hacia donde se mueve
		FRotator NuevaRotacion = DireccionNormalizada.Rotation();
		SetActorRotation(NuevaRotacion);
	}
}

// Called to bind functionality to input
void AEnemigo::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

