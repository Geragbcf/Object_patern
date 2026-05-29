#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TurtleBase.generated.h"

class UStaticMeshComponent;
class UAudioComponent;
class UNiagaraSystem;
class USoundBase;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTurtleOnFinished, class ATurtleBase*, Turtle);

UENUM(BlueprintType)
enum class ETurtleMovementState : uint8
{
	Moving,
	Waiting,
	GoingBack
};

UCLASS(Abstract, Blueprintable)
class OBJECT_PATERN_API ATurtleBase : public AActor
{
	GENERATED_BODY()

public:
	ATurtleBase();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AGameSetting|Movement")
	float AcceptanceRadius = 50.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AGameSetting|Movement")
	float Speed = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AGameSetting|Movement")
	bool bIsStop = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AGameSetting|Movement", meta = (EditCondition = "bIsStop"))
	float GoTime = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AGameSetting|Movement", meta = (EditCondition = "bIsStop"))
	float AdditionalActionTime = 0.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AGameSetting|Movement", meta = (EditCondition = "bIsStop"))
	bool bIsGoBack = false;

	//---
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AGameSetting|Effects")
	UNiagaraSystem* SpawnVFX;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AGameSetting|Effects")
	USoundBase* SpawnSFX;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AGameSetting|Effects")
	UNiagaraSystem* FinishVFX;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AGameSetting|Effects")
	USoundBase* FinishSFX;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AGameSetting|Effects")
	USoundBase* MovementSFX;

	UPROPERTY(BlueprintAssignable)
	FTurtleOnFinished OnTurtleFinished;

	void StartMovement(FVector InTargetLocation);

protected:
	virtual void BeginPlay() override;

	void StartMovingInternal();

	UFUNCTION()
	void OnMoveTick();

	UFUNCTION()
	void OnGoTimeElapsed();

	UFUNCTION()
	void OnGoBackTick();

	UFUNCTION()
	void OnResumeMoving();

	UPROPERTY(VisibleAnywhere)
	UAudioComponent* MovementAudioComponent;

	UPROPERTY(VisibleAnywhere)
	UStaticMeshComponent* MeshComponent;

	FTimerHandle MoveTimerHandle;
	FTimerHandle WaitTimerHandle;

	FVector TargetLocation;
	FVector StartLocation;
	ETurtleMovementState CurrentState = ETurtleMovementState::Moving;

	void SpawnVFXWithCleanup(UNiagaraSystem* VFXAsset, FVector Location);
	void MoveTowardTarget();
	void MoveBackward();
	void CheckReachedTarget();
	void OnFinished();
	void UpdateMovementAudio();
};
