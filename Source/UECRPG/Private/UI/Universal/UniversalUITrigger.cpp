// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Universal/UniversalUITrigger.h"

#include "Runtime/UMG/Public/Components/Button.h"
#include "Runtime/UMG/Public/Components/TextBlock.h"

void UUniversalUITrigger::NativePreConstruct()
{
	Super::NativePreConstruct();
	if (!TextContent.IsEmpty())
	{
		ButtonText->SetText(TextContent);
	}
}

void UUniversalUITrigger::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	Button->OnClicked.AddDynamic(this, &UUniversalUITrigger::OnClickAction);
}

void UUniversalUITrigger::SetText(const FString& Text)
{
	if (!Text.IsEmpty())
	{
		ButtonText->SetText(FText::FromString(Text));
	}
}

void UUniversalUITrigger::OnClickAction()
{
	if (OnTriggerDelegate.IsBound())
	{
		OnTriggerDelegate.Broadcast();
	}
}
