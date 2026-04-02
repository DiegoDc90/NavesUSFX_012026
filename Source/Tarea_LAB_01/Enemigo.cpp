// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemigo.h"

#include "Components/StaticMeshComponent.h" 
#include "UObject/ConstructorHelpers.h"

// Sets default values
AEnemigo::AEnemigo()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	// sirve para activar la función Tick, que se llama cada frame para actualizar el comportamiento de la nave enemiga, y se puede desactivar si no se necesita para mejorar el rendimiento del juego
	PrimaryActorTick.bCanEverTick = true;
	/* create default subobject sirve para crear un componente de malla estática, que es el que se va a mostrar en pantalla,
	y se asigna a la variable MallaEnemigo para poder referenciarlo en otras partes del código
	 se pone dos veces mallaenemigo porque el primer mallaenemigo es el nombre del componente que se va a crear,
	 y el segundo mallaenemigo es la variable a la que se va a asignar el componente creado
	la diferencia entre el nombre del componente y la variable es que el nombre del componente se usa para referenciarlo
	en otras partes del código, mientras que la variable se usa para almacenar el componente creado y poder acceder a sus 
	propiedades y métodos el que esta entre comillas es el nombre del componente, y se puede usar para referenciarlo en otras partes
	del código, mientras que la variable es la que se va a usar para almacenar el componente creado y poder acceder a sus propiedades y métodos
	el que esta antes del = es el nombre del componente, y se puede usar para referenciarlo en otras partes del código, mientras que la variable
	es la que se va a usar para almacenar el componente creado y poder acceder a sus propiedades y métodos*/
	MallaEnemigo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaEnemigo"));
	//rootcomponent sirve para asignar el componente de malla estática como el componente raíz del actor,
	// lo que significa que la posición, rotación y escala del actor se van a basar en el componente de malla estática, y se puede usar para mover,
	// rotar o escalar el actor completo usando el componente de malla estática
	RootComponent = MallaEnemigo;
	// ConstructorHelpers::FObjectFinder sirve para buscar un objeto en el proyecto de Unreal Engine, en este caso, se busca una malla estática llamada 
	// "1M_Cube" que se encuentra en la carpeta "Geometry/Meshes" del proyecto, y se asigna a la variable Malla para poder usarla posteriormente
	// //------------------------------
	// static se usa para que la variable Malla sea compartida entre todas las instancias de la clase AEnemigo, lo que significa que solo se va a cargar una vez
	// la malla estática en memoria, y todas las instancias de AEnemigo van a usar la misma malla estática, lo que mejora el rendimiento del juego al evitar cargar múltiples copias de la misma malla estática en memoria
	static ConstructorHelpers::FObjectFinder<UStaticMesh> Malla(TEXT("StaticMesh'/Game/TwinStick/Meshes/TwinStickUFO.TwinStickUFO'"));
	//succeeded sirve para verificar si la búsqueda de la malla estática fue exitosa, y si es así, se asigna la malla estática encontrada
	// al componente de malla estática del actor, lo que hace que el actor se muestre en pantalla con la malla estática encontrada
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
	/*por.el.momento.descativa.ya.que.no.necesitamos.mostrar.enemigo.sino asus.hijas
	PuntosRuta.Add(FVector(1000.0f, 0.0f, 250.0f));
	PuntosRuta.Add(FVector(1000.0f, 1000.0f, 250.0f));
	PuntosRuta.Add(FVector(0.0f, 1000.0f, 250.0f));
	PuntosRuta.Add(FVector(0.0f, 0.0f, 250.0f));
	*/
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

