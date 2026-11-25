// Fill out your copyright notice in the Description page of Project Settings.


#include "SubSystem/GlobalEventSystem.h"

void UGlobalEventSystem::Deinitialize()
{
	Super::Deinitialize();
	OnInteractFinish.Clear();
}

void UGlobalEventSystem::BroadcastInteractFinish() const
{
	if (OnInteractFinish.IsBound())
	{
		OnInteractFinish.Broadcast();
	}
}
