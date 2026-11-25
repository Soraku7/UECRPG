// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/Component/InteractComponent.h"

#include "Function/GlobalFunc.h"
#include "Interfaces/InteractInterface.h"
#include "Runtime/UMG/Public/Components/WidgetComponent.h"
#include "SubSystem/GlobalEventSystem.h"
#include "UI/Universal/UniversalUITrigger.h"


// Sets default values for this component's properties
UInteractComponent::UInteractComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;
	InteractWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("InteractWidget"));

	// ...
}


void UInteractComponent::OnRegister()
{
	Super::OnRegister();
	if (InteractWidget && GetOwner())
	{
		if (!InteractWidget->IsRegistered())
		{
			InteractWidget->RegisterComponent();
		}

		if (USceneComponent* RootComp = GetOwner()->GetRootComponent())
		{
			InteractWidget->AttachToComponent(RootComp, FAttachmentTransformRules::KeepRelativeTransform);
		}
	}
}

void UInteractComponent::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                        UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
                                        const FHitResult& SweepResult)
{
	if (!bInteractEnabled)
	{
		return;
	}

	if (IsValid(OtherComp) && OtherActor == UGlobalFunc::GetPlayerController()->GetCurCharacter())
	{
		Trigger->SetVisibility(ESlateVisibility::Visible);
		InTriggerActorCount++;
	}
}

void UInteractComponent::OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
                                      UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (!bInteractEnabled)
	{
		return;
	}

	if (IsValid(OtherComp) && OtherActor == UGlobalFunc::GetPlayerController()->GetCurCharacter())
	{
		InTriggerActorCount--;
		if (InTriggerActorCount == 0)
		{
			Trigger->SetVisibility(ESlateVisibility::Collapsed);
		}
	}
}

void UInteractComponent::OnInteractFinish()
{
	if (!bInteractEnabled)
	{
		return;
	}

	bIsInteracting = false;
	if (bCanRepeat && InTriggerActorCount > 0)
	{
		Trigger->SetVisibility(ESlateVisibility::Visible);
	}
}

void UInteractComponent::MakeInteraction()
{
	if (IInteractInterface* OwnerInterface = Cast<IInteractInterface>(GetOwner()))
	{
		OwnerInterface->MakeInteraction();
		UGlobalFunc::GetPlayerController()->GetCurCharacter()->GetController()->StopMovement();
		Trigger->SetVisibility(ESlateVisibility::Collapsed);
		bIsInteracting = false;
	}
}

// Called when the game starts
void UInteractComponent::BeginPlay()
{
	Super::BeginPlay();

	InteractWidget->InitWidget();
	const auto Widget = InteractWidget->GetWidget();
	if (IsValid(Widget) && Widget->IsA(UUniversalUITrigger::StaticClass()))
	{
		Trigger = Cast<UUniversalUITrigger>(Widget);
		Trigger->SetText(InteractText);
		Trigger->OnTriggerDelegate.AddDynamic(this, &UInteractComponent::MakeInteraction);
		Trigger->SetVisibility(ESlateVisibility::Collapsed);
	}

	this->OnComponentBeginOverlap.AddDynamic(this, &UInteractComponent::OnOverlapBegin);
	this->OnComponentEndOverlap.AddDynamic(this, &UInteractComponent::OnOverlapEnd);
	UGlobalFunc::GetSubsystem<UGlobalEventSystem>()->OnInteractFinish.AddDynamic(
		this, &UInteractComponent::OnInteractFinish);
}


// Called every frame
void UInteractComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                       FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}
