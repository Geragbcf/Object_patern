#include "Nest.h"
#include "TurtleBase.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"

ANest::ANest()
{
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	MeshComponent->SetupAttachment(RootComponent);
}

void ANest::SpawnTurtle()
{
	if (!TurtleClass || !TargetPoint)
	{
		UE_LOG(LogTemp, Warning, TEXT("void ANest::SpawnTurtle"));
		return;
	}

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	ATurtleBase* Turtle = GetWorld()->SpawnActor<ATurtleBase>(TurtleClass, GetActorLocation(), FRotator::ZeroRotator, Params);
	if (Turtle)
	{
		Turtle->StartMovement(TargetPoint->GetActorLocation());
		Turtle->OnTurtleFinished.AddDynamic(this, &ANest::OnTurtleFinishedCallback);
		SpawnedTurtle = Turtle;
	}
}

void ANest::OnTurtleFinishedCallback(ATurtleBase* Turtle)
{
	SpawnedTurtle = nullptr;
}
