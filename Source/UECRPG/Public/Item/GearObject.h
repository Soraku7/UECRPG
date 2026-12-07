// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ItemObject.h"
#include "GearObject.generated.h"

/**
 * 
 */
UCLASS()
class UECRPG_API UGearObject : public UItemObject
{
	GENERATED_BODY()

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, DisplayName = "Gear Data")
	FGearData GearData;

public:
	FORCEINLINE FGearData GetGearData() const { return GearData; }
};
