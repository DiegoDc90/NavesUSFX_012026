// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemigo.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
AEnemigo::AEnemigo()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	MallaEnemigo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaEnemigo"));
	RootComponent = MallaEnemigo;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Torus.Shape_Torus'"));

	if (MallaAsset.Succeeded())
	{
		MallaEnemigo->SetStaticMesh(MallaAsset.Object);
	}



}

// Called when the game starts or when spawned
void AEnemigo::BeginPlay()
{
	Super::BeginPlay();

    PosicionInicial = GetActorLocation();
    PuntosRuta.Empty();

    // Agregar punto inicial
    PuntosRuta.Add(PosicionInicial);

    // Generar 10 waypoints aleatorios (líneas rectas H/V/D)
    for (int32 i = 0; i < 10; i++)
    {
        float X = FMath::RandRange(WorldLimitesMin.X, WorldLimitesMax.X);
        float Y = FMath::RandRange(WorldLimitesMin.Y, WorldLimitesMax.Y);
        FVector NuevoPuntoRuta(X, Y, PosicionInicial.Z);  // Mantiene altura
        PuntosRuta.Add(NuevoPuntoRuta);
    }

    IndicePuntoRutaActual = 1;
}

// Called every frame
void AEnemigo::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	//edit 2 , lógica de movimiento autónomo o de ruta
    if (!bMovimientoAutonomo)
    {
        // 1. Aumentamos el ángulo basado en el tiempo
        TiempoAcumulado += DeltaTime * VelocidadOrbita;

        // 2. Ajuste de Radio Suave (Interpolación)
        // Si el GameMode manda una posición muy cercana al Pawn, asumimos Sistema Solar
        // Si manda una posición de fila, usamos el radio pequeño
        float RadioDeseado = (FVector::Dist(PosicionDestinoGameMode, GetActorLocation()) > 1000.0f) ? RadioSistemaSolar : RadioEnFila;
        RadioOrbitaActual = FMath::FInterpTo(RadioOrbitaActual, RadioDeseado, DeltaTime, 2.0f);

        // 3. Cálculo de la posición orbital (Seno y Coseno)
        float OffsetX = FMath::Cos(TiempoAcumulado) * RadioOrbitaActual;
        float OffsetY = FMath::Sin(TiempoAcumulado) * RadioOrbitaActual;

        // El centro es lo que nos mandó el GameMode (Pawn o Punto de Fila)
        FVector PuntoOrbital = PosicionDestinoGameMode + FVector(OffsetX, OffsetY, 0.0f);

        FVector PosicionActual = GetActorLocation();
        float Distancia = FVector::Dist(PosicionActual, PuntoOrbital);

        // 4. Movimiento fluido hacia el punto orbital (SIN TEMBLORES)
        if (Distancia > 2.0f) // Redujimos la tolerancia para mayor precisión
        {
            float VelocidadAjustada = VelocidadMovimiento * 1.8f;

            // LA MAGIA: VInterpConstantTo calcula la dirección, mueve la nave y EVITA que se pase de largo
            FVector NuevaUbicacion = FMath::VInterpConstantTo(PosicionActual, PuntoOrbital, DeltaTime, VelocidadAjustada);
            SetActorLocation(NuevaUbicacion);

            // Rotación estética: La nave siempre mira hacia donde se mueve
            FVector Direccion = (PuntoOrbital - PosicionActual).GetSafeNormal();
            FRotator NuevaRotacion = Direccion.Rotation();
            SetActorRotation(NuevaRotacion);
        }
    }
    // fin de edit 
    else if (PuntosRuta.Num() > 1)
    {
        FVector UbicacionActual = GetActorLocation();
        FVector UbicacionDestino = PuntosRuta[IndicePuntoRutaActual];

        float Distancia = FVector::Dist(UbicacionActual, UbicacionDestino);

        if (Distancia <= Tolerancia)
        {
            // Waypoint alcanzado, siguiente
            IndicePuntoRutaActual++;
            if (IndicePuntoRutaActual >= PuntosRuta.Num())
            {
                // Volver al inicio
                IndicePuntoRutaActual = 0;
            }
        }
        else
        {
            // Mover en línea recta
            FVector Direccion = (UbicacionDestino - UbicacionActual).GetSafeNormal();
            FVector NuevaUbicacion = UbicacionActual + (Direccion * VelocidadMovimiento * DeltaTime);
            SetActorLocation(NuevaUbicacion);
        }
    }
}

