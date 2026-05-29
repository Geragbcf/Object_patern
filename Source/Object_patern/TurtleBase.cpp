#include "TurtleBase.h"
#include "Components/StaticMeshComponent.h"
#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "NiagaraSystem.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"

ATurtleBase::ATurtleBase()
{
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.TickInterval = 0.0f;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	MeshComponent->SetupAttachment(RootComponent);

	MovementAudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("MovementAudio"));
	MovementAudioComponent->SetupAttachment(RootComponent);
	MovementAudioComponent->bAutoActivate = false;
}

void ATurtleBase::BeginPlay()
{
	Super::BeginPlay();
}

void ATurtleBase::StartMovement(FVector InTargetLocation)
{
	TargetLocation = InTargetLocation;
	StartLocation = GetActorLocation();
	CurrentState = ETurtleMovementState::Moving;

	SpawnVFXWithCleanup(SpawnVFX, GetActorLocation());
	if (SpawnSFX)
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), SpawnSFX, GetActorLocation());
	}

	if (MovementSFX && MovementAudioComponent)
	{
		MovementAudioComponent->SetSound(MovementSFX);
		MovementAudioComponent->Play();
	}

	StartMovingInternal();
}

void ATurtleBase::StartMovingInternal()
{
	CurrentState = ETurtleMovementState::Moving;
	UpdateMovementAudio();

	GetWorldTimerManager().SetTimer(MoveTimerHandle, this, &ATurtleBase::OnMoveTick, GetWorld()->GetDeltaSeconds(), true);

	if (bIsStop)
	{
		GetWorldTimerManager().SetTimer(WaitTimerHandle, this, &ATurtleBase::OnGoTimeElapsed, GoTime, false);
	}
}

void ATurtleBase::OnMoveTick()
{
	MoveTowardTarget();
	CheckReachedTarget();
}

void ATurtleBase::OnGoTimeElapsed()
{
	GetWorldTimerManager().ClearTimer(MoveTimerHandle);

	if (bIsGoBack)
	{
		CurrentState = ETurtleMovementState::GoingBack;
		UpdateMovementAudio();
		GetWorldTimerManager().SetTimer(MoveTimerHandle, this, &ATurtleBase::OnGoBackTick, GetWorld()->GetDeltaSeconds(), true);
	}
	else
	{
		CurrentState = ETurtleMovementState::Waiting;
		UpdateMovementAudio();
	}

	GetWorldTimerManager().SetTimer(WaitTimerHandle, this, &ATurtleBase::OnResumeMoving, AdditionalActionTime, false);
}

void ATurtleBase::OnGoBackTick()
{
	MoveBackward();
}

void ATurtleBase::OnResumeMoving()
{
	GetWorldTimerManager().ClearTimer(MoveTimerHandle);
	GetWorldTimerManager().ClearTimer(WaitTimerHandle);
	StartMovingInternal();
}

void ATurtleBase::SpawnVFXWithCleanup(UNiagaraSystem* VFXAsset, FVector Location)
{
	if (!VFXAsset)
	{
		return;
	}

	UNiagaraComponent* VFX = UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), VFXAsset, Location);
	if (VFX)
	{
		FTimerHandle VFXTimer;
		GetWorldTimerManager().SetTimer(VFXTimer, FTimerDelegate::CreateLambda([VFX]()
		{
			if (IsValid(VFX))
			{
				VFX->Deactivate();
				VFX->DestroyComponent();
			}
		}), 3.0f, false);
	}
}

void ATurtleBase::MoveTowardTarget()
{
	float DeltaTime = GetWorld()->GetDeltaSeconds();
	FVector Direction = (TargetLocation - GetActorLocation()).GetSafeNormal();
	FVector NewLocation = GetActorLocation() + Direction * Speed * DeltaTime;
	SetActorLocation(NewLocation, true);

	if (!Direction.IsNearlyZero())
	{
		SetActorRotation(Direction.Rotation());
	}
}

void ATurtleBase::MoveBackward()
{
	float DeltaTime = GetWorld()->GetDeltaSeconds();
	FVector Direction = (TargetLocation - GetActorLocation()).GetSafeNormal();
	FVector NewLocation = GetActorLocation() - Direction * Speed * DeltaTime;
	SetActorLocation(NewLocation, true);

	if (!Direction.IsNearlyZero())
	{
		SetActorRotation((-Direction).Rotation());
	}
}

void ATurtleBase::CheckReachedTarget()
{
	if (CurrentState != ETurtleMovementState::Moving)
	{
		return;
	}

	if (FVector::Dist(GetActorLocation(), TargetLocation) <= AcceptanceRadius)
	{
		OnFinished();
	}
}

void ATurtleBase::OnFinished()
{
	GetWorldTimerManager().ClearTimer(MoveTimerHandle);
	GetWorldTimerManager().ClearTimer(WaitTimerHandle);

	SpawnVFXWithCleanup(FinishVFX, GetActorLocation());
	if (FinishSFX)
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), FinishSFX, GetActorLocation());
	}

	if (MovementAudioComponent && MovementAudioComponent->IsPlaying())
	{
		MovementAudioComponent->Stop();
	}

	OnTurtleFinished.Broadcast(this);

	Destroy();
}

void ATurtleBase::UpdateMovementAudio()
{
	if (!MovementAudioComponent || !MovementSFX)
	{
		return;
	}

	if (CurrentState == ETurtleMovementState::Moving)
	{
		if (!MovementAudioComponent->IsPlaying())
		{
			MovementAudioComponent->Play();
		}
	}
	else
	{
		if (MovementAudioComponent->IsPlaying())
		{
			MovementAudioComponent->Stop();
		}
	}
}
