// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GearObject.h"
#include "ItemObject.h"
#include "ArmorObject.generated.h"

/**
 * 
 */
UCLASS()
class UECRPG_API UArmorObject : public UGearObject
{
	GENERATED_BODY()

protected:
	EArmorType ArmorType;

public:
	virtual void Initialized(const int32 InItemID) override;

	FORCEINLINE EArmorType GetArmorType() const { return ArmorType; }

};
