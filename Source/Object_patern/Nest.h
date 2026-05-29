#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Nest.generated.h"

class ATurtleBase;

UCLASS(Blueprintable)
class OBJECT_PATERN_API ANest : public AActor
{
	GENERATED_BODY()

public:
	ANest();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AGameSetting|Setup")
	TSubclassOf<ATurtleBase> TurtleClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AGameSetting|Setup")
	AActor* TargetPoint;

	UFUNCTION(BlueprintCallable, Category = "AGameSetting|Nest")
	void SpawnTurtle();

protected:
	UPROPERTY()
	ATurtleBase* SpawnedTurtle;

	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* MeshComponent;

	UFUNCTION()
	void OnTurtleFinishedCallback(ATurtleBase* Turtle);
};
