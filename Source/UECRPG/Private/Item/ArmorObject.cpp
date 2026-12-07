// Fill out your copyright notice in the Description page of Project Settings.


#include "Item/ArmorObject.h"

#include "Function/GlobalFunc.h"
#include "SubSystem/DataSystem.h"

void UArmorObject::Initialized(const int32 InItemID)
{
	Super::Initialized(InItemID);

	const auto TbArmorData = UGlobalFunc::GetSubsystem<UDataSystem>()->GetTbArmorData(InItemID);
	if (TbArmorData)
	{
		GearData = FGearData(TbArmorData);
		ArmorType = static_cast<EArmorType>(TbArmorData->type);
	}
}
