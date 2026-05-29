#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MainWidget.generated.h"

class ANest;
class UHorizontalBox;

UCLASS()
class UNestButtonHelper : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY()
	ANest* Nest;

	UFUNCTION()
	void OnButtonClicked();
};

UCLASS()
class OBJECT_PATERN_API UMainWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(meta = (BindWidget))
	UHorizontalBox* ButtonContainer;

	void AddNestButton(ANest* Nest, const FString& Label);
};
