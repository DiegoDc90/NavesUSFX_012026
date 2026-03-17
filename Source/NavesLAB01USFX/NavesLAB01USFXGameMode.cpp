// Copyright Epic Games, Inc. All Rights Reserved.

#include "NavesLAB01USFXGameMode.h"
#include "NavesLAB01USFXPawn.h"
#include "Enemigo.h"
#include "UObject/ConstructorHelpers.h"
#include "Kismet/GameplayStatics.h"

ANavesLAB01USFXGameMode::ANavesLAB01USFXGameMode()
{
    // Establecer la clase por defecto del Pawn
    DefaultPawnClass = ANavesLAB01USFXPawn::StaticClass();


    // Le decimos a Unreal que ENCIENDA el Tick para este GameMode
    PrimaryActorTick.bCanEverTick = true;
}

void ANavesLAB01USFXGameMode::BeginPlay()
{
    Super::BeginPlay();

    UWorld* World = GetWorld();
    if (!World) return;

    // 1. Spawn de las 20 naves
    for (int32 i = 0; i < 20; i++)
    {
        FVector UbicacionSpawn(-800 + (i * 60), 200 + FMath::Sin(i) * 100, 150);
        AEnemigo* NuevaNave = World->SpawnActor<AEnemigo>(AEnemigo::StaticClass(), UbicacionSpawn, FRotator::ZeroRotator);

        if (NuevaNave)
        {
            NuevaNave->bMovimientoAutonomo = false; 
            AEnemigos.Add(NuevaNave);
            UE_LOG(LogTemp, Warning, TEXT("Nave %d lista en el hangar"), i);
        }
    }

    // 2. Referencia al jugador
    PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);

    // 3. Timer de 5 segundos para rotar los 3 estados
    GetWorldTimerManager().SetTimer(TimerFormacion, this, &ANavesLAB01USFXGameMode::AlternarEstado, 5.0f, true);
}

void ANavesLAB01USFXGameMode::AlternarEstado()
{
    // Solo alterna entre Círculo y Línea
    EstadoActual = (EstadoActual == EEstadoFormacion::Circulo) ? EEstadoFormacion::Linea : EEstadoFormacion::Circulo;

    FString FaseTexto = (EstadoActual == EEstadoFormacion::Circulo) ? "ESCUDO CIRCULAR (SISTEMA SOLAR)" : "FILA DE ATAQUE FRONTAL";
    UE_LOG(LogTemp, Warning, TEXT(">>> CAMBIO DE FASE: %s <<<"), *FaseTexto);
}


void ANavesLAB01USFXGameMode::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!PlayerPawn || AEnemigos.Num() == 0) return;

    FVector UbicacionPawn = PlayerPawn->GetActorLocation();
    FRotator RotacionPawn = PlayerPawn->GetActorRotation();

    for (int32 i = 0; i < AEnemigos.Num(); i++)
    {
        AEnemigo* Nave = AEnemigos[i];
        if (!Nave) continue;

        if (EstadoActual == EEstadoFormacion::Circulo)
        {
            // MODO SISTEMA SOLAR: Orbitan al Pawn
            float Angulo = ((2.0f * PI) / AEnemigos.Num()) * i;
            float Radio = 700.0f;

            float X = FMath::Cos(Angulo + GetWorld()->GetTimeSeconds()) * Radio;
            float Y = FMath::Sin(Angulo + GetWorld()->GetTimeSeconds()) * Radio;

            Nave->PosicionDestinoGameMode = UbicacionPawn + FVector(X, Y, 0);
        }
        else if (EstadoActual == EEstadoFormacion::Linea)
        {
            // MODO LÍNEA: Fila recta frente al Pawn
            FVector PosicionBase = UbicacionPawn + (RotacionPawn.Vector() * 500.0f);
            FVector OffsetLocal(0, (i - 10) * EspaciadoVertical, 0);

            Nave->PosicionDestinoGameMode = PosicionBase + RotacionPawn.RotateVector(OffsetLocal);
        }
    }
}