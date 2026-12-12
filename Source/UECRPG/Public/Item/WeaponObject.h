// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GearObject.h"
#include "WeaponObject.generated.h"

/**
 * 
 */
UCLASS()
class UECRPG_API UWeaponObject : public UGearObject
{
	GENERATED_BODY()

protected:
	EWeaponType WeaponType;

	EWeaponAtkType AtkType;

	bool bIsTwoHand;

	FWeaponData WeaponData;

	TArray<FString> AbilityArray;

	int32 CurAmmo;

public:
	virtual void Initialized(const int32 InItemID) override;

	UFUNCTION(BlueprintCallable, Category = "WeaponObject")
	FORCEINLINE EWeaponType GetWeaponType() const
	{
		return WeaponType;
	}

	UFUNCTION(BlueprintCallable, Category = "WeaponObject")
	FORCEINLINE EWeaponAtkType GetWeaponAtkType() const
	{
		return AtkType;
	}

	UFUNCTION(BlueprintCallable, Category = "WeaponObject")
	FORCEINLINE bool IsTwoHand() const
	{
		return bIsTwoHand;
	}

	UFUNCTION(BlueprintCallable, Category = "WeaponObject")
	FORCEINLINE FWeaponData GetWeaponData()
	{
		return WeaponData;
	}
};
