#include "MainWidget.h"
#include "Nest.h"
#include "Components/HorizontalBox.h"
#include "Components/HorizontalBoxSlot.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"

void UNestButtonHelper::OnButtonClicked()
{
	if (Nest)
	{
		Nest->SpawnTurtle();
	}
}

void UMainWidget::AddNestButton(ANest* Nest, const FString& Label)
{
	if (!ButtonContainer || !Nest)
	{
		return;
	}

	UButton* Button = NewObject<UButton>(this);
	UTextBlock* Text = NewObject<UTextBlock>(this);
	Text->SetText(FText::FromString(Label));
	Button->AddChild(Text);

	UNestButtonHelper* Helper = NewObject<UNestButtonHelper>(this);
	Helper->Nest = Nest;
	Button->OnClicked.AddDynamic(Helper, &UNestButtonHelper::OnButtonClicked);

	UHorizontalBoxSlot* Slot = ButtonContainer->AddChildToHorizontalBox(Button);
	if (Slot)
	{
		Slot->SetPadding(FMargin(5.0f));
	}
}
