#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TestGameMode.generated.h"

class UMainWidget;

UCLASS()
class OBJECT_PATERN_API ATestGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ATestGameMode();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UMainWidget> MainWidgetClass;

	virtual void BeginPlay() override;

protected:
	UPROPERTY()
	UMainWidget* MainWidget;
};
