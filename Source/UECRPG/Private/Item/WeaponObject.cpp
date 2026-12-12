// Fill out your copyright notice in the Description page of Project Settings.


#include "Item/WeaponObject.h"

#include "Function/GlobalFunc.h"
#include "SubSystem/DataSystem.h"

void UWeaponObject::Initialized(const int32 InItemID)
{
	Super::Initialized(InItemID);

	const auto TbWeaponData = UGlobalFunc::GetSubsystem<UDataSystem>()->GetTbWeaponData(InItemID);

	if (TbWeaponData != nullptr)
	{
		GearData = FGearData(TbWeaponData);
		WeaponData = FWeaponData(TbWeaponData);

		WeaponType = static_cast<EWeaponType>(TbWeaponData->type);

		if (AtkType == EWeaponAtkType::Range)
		{
			CurAmmo = WeaponData.ClipAmmo;
		}
	}
}
