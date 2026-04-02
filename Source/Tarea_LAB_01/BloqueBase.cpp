// Fill out your copyright notice in the Description page of Project Settings.


#include "BloqueBase.h"

// Sets default values
ABloqueBase::ABloqueBase()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	MallaBloque = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaBloque"));
	RootComponent = MallaBloque;
	static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaBloqueAsset(TEXT("StaticMesh'/Game/Geometry/Meshes/1M_Cube.1M_Cube'"));
	if (MallaBloqueAsset.Succeeded())
	{
		MallaBloque->SetStaticMesh(MallaBloqueAsset.Object);
		UE_LOG(LogTemp, Warning, TEXT("MallaBloqueAsset cargado correctamente."));
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Error al cargar MallaBloqueAsset."));
	}
}

// Called when the game starts or when spawned
void ABloqueBase::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ABloqueBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

