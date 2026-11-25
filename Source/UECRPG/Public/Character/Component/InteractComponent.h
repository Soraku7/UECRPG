// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/CapsuleComponent.h"
#include "InteractComponent.generated.h"


class UUniversalUITrigger;
class UWidgetComponent;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class UECRPG_API UInteractComponent : public UCapsuleComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UInteractComponent();

public:
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	TObjectPtr<UWidgetComponent> InteractWidget;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, category = Config, DisplayName = "Interact Widget")
	FString InteractText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, category = Config, DisplayName = "Is interact widget")
	bool bInteractEnabled = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, category = Config, DisplayName ="Is repeat interact")
	bool bCanRepeat = true;

	UPROPERTY()
	TObjectPtr<UUniversalUITrigger> Trigger;

private:
	bool bIsInteracting = false;

	uint8 InTriggerActorCount;

public:
	virtual void OnRegister() override;

	virtual void BeginPlay() override;

protected:
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	                    UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
	                    const FHitResult& SweepResult);

	UFUNCTION()
	void OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	                  UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	UFUNCTION()
	void OnInteractFinish();

public:
	UFUNCTION()
	void MakeInteraction();

	FORCEINLINE void SetCanInteract(const bool bEnable) { bInteractEnabled = bEnable; }
};
