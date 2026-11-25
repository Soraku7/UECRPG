// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Runtime/UMG/Public/Blueprint/UserWidget.h"
#include "UniversalUITrigger.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FUniversalUISignature);

class UTextBlock;
class UButton;
/**
 * 
 */
UCLASS()
class UECRPG_API UUniversalUITrigger : public UUserWidget
{
	GENERATED_BODY()

protected:
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UButton> Button;

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UTextBlock> ButtonText;

	UPROPERTY(BlueprintReadOnly, DisplayName = "TextContent")
	FText TextContent;

public:
	FUniversalUISignature OnTriggerDelegate;

protected:
	virtual void NativePreConstruct() override;

	virtual void NativeOnInitialized() override;

public:
	virtual void SetText(const FString& Text);

protected:
	UFUNCTION()
	virtual void OnClickAction();
};
