// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Inventory/ItemTypeToggle.h"

#include "UECRPG.h"
#include "Function/GlobalFunc.h"

void UItemTypeToggle::RefreshData(const EItemType InType)
{
	ItemType = InType;
	SetText(UGlobalFunc::GetLocalNameByEnum(InType));
}
