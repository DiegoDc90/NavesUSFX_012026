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
            NuevaNave->bMovimientoAutonomo = true; // Inician en modo libre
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
    // Ciclo de estados: Autonomo -> Circulo -> Linea -> Autonomo...
    if (EstadoActual == EEstadoFormacion::Autonomo) EstadoActual = EEstadoFormacion::Circulo;
    else if (EstadoActual == EEstadoFormacion::Circulo) EstadoActual = EEstadoFormacion::Linea;
    else EstadoActual = EEstadoFormacion::Autonomo;

    FString FaseTexto;
    if (EstadoActual == EEstadoFormacion::Autonomo) FaseTexto = "PATRULLAJE LIBRE";
    else if (EstadoActual == EEstadoFormacion::Circulo) FaseTexto = "ESCUDO CIRCULAR (SISTEMA SOLAR)";
    else FaseTexto = "FILA DE ATAQUE FRONTAL";

    UE_LOG(LogTemp, Warning, TEXT(">>> CAMBIO DE FASE: %s <<<"), *FaseTexto);
}

void ANavesLAB01USFXGameMode::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // Verificación de seguridad
    if (!PlayerPawn || AEnemigos.Num() == 0) return;

    FVector UbicacionPawn = PlayerPawn->GetActorLocation();
    FRotator RotacionPawn = PlayerPawn->GetActorRotation();

    for (int32 i = 0; i < AEnemigos.Num(); i++)
    {
        AEnemigo* Nave = AEnemigos[i];
        if (!Nave) continue;

        if (EstadoActual == EEstadoFormacion::Autonomo)
        {
            // Las naves se mueven por su cuenta usando sus waypoints aleatorios
            Nave->bMovimientoAutonomo = true;
        }
        else if (EstadoActual == EEstadoFormacion::Circulo)
        {
            // MODO SISTEMA SOLAR: Orbitan al Pawn
            Nave->bMovimientoAutonomo = false;

            float Angulo = ((2.0f * PI) / AEnemigos.Num()) * i;
            float Radio = 700.0f; // Radio del "Sistema Solar"

            // Hacemos que el círculo gire sobre sí mismo con el tiempo del mundo
            float X = FMath::Cos(Angulo + GetWorld()->GetTimeSeconds()) * Radio;
            float Y = FMath::Sin(Angulo + GetWorld()->GetTimeSeconds()) * Radio;

            Nave->PosicionDestinoGameMode = UbicacionPawn + FVector(X, Y, 0);
        }
        else if (EstadoActual == EEstadoFormacion::Linea)
        {
            // MODO LÍNEA: Fila recta frente al Pawn
            Nave->bMovimientoAutonomo = false;

            FVector PosicionBase = UbicacionPawn + (RotacionPawn.Vector() * 500.0f);
            FVector OffsetLocal(0, (i - 10) * EspaciadoVertical, 0);

            Nave->PosicionDestinoGameMode = PosicionBase + RotacionPawn.RotateVector(OffsetLocal);
        }
    }
}