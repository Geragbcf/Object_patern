#include "TestGameMode.h"
#include "MainWidget.h"
#include "MainPlayerController.h"
#include "Nest.h"
#include "Camera/CameraActor.h"
#include "Kismet/GameplayStatics.h"

ATestGameMode::ATestGameMode()
{
	PlayerControllerClass = AMainPlayerController::StaticClass();
}

void ATestGameMode::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (PC)
	{
		TArray<AActor*> Cameras;
		UGameplayStatics::GetAllActorsOfClass(this, ACameraActor::StaticClass(), Cameras);
		if (Cameras.Num() > 0)
		{
			PC->SetViewTarget(Cameras[0]);
		}

		PC->bShowMouseCursor = true;

		FInputModeGameAndUI InputMode;
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		InputMode.SetHideCursorDuringCapture(false);
		PC->SetInputMode(InputMode);
	}

	TArray<AActor*> FoundNests;
	UGameplayStatics::GetAllActorsOfClass(this, ANest::StaticClass(), FoundNests);
	FoundNests.Sort([](const AActor& A, const AActor& B) {
		return A.GetName() < B.GetName();
	});

	if (MainWidgetClass)
	{
		MainWidget = CreateWidget<UMainWidget>(PC, MainWidgetClass);
		if (MainWidget)
		{
			int32 Index = 1;
			for (AActor* Actor : FoundNests)
			{
				if (ANest* Nest = Cast<ANest>(Actor))
				{
					MainWidget->AddNestButton(Nest, FString::Printf(TEXT("%d"), Index++));
				}
			}
			MainWidget->AddToViewport();
		}
	}
}
