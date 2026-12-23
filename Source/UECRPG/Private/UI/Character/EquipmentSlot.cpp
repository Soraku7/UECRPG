// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Character/EquipmentSlot.h"

#include "Character/Component/EquipComponent.h"
#include "Components/Image.h"
#include "Item/ArmorObject.h"
#include "Item/WeaponObject.h"

void UEquipmentSlot::NativeOnDragEnter(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent,
                                       UDragDropOperation* InOperation)
{
	Super::NativeOnDragEnter(InGeometry, InDragDropEvent, InOperation);
}

void UEquipmentSlot::NativeOnDragLeave(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	Super::NativeOnDragLeave(InDragDropEvent, InOperation);
}

bool UEquipmentSlot::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent,
                                  UDragDropOperation* InOperation)
{
	return Super::NativeOnDrop(InGeometry, InDragDropEvent, InOperation);
}

void UEquipmentSlot::RefreshEquipInfo(UEquipComponent* InEquipComponent)
{
	EquipComponent = InEquipComponent;

	switch (SlotType)
	{
	case EItemType::Armor:
		if (const auto EquippedArmor = EquipComponent->GetArmors().FindRef(static_cast<EArmorType>(SlotIndex)))
		{
			RefreshData(EquippedArmor);
		}
		else
		{
			RefreshData(nullptr);
		}
		break;
	case EItemType::Weapon:
		if (const auto EquippedWeapon = EquipComponent->GetWeapons().FindRef(SlotIndex))
		{
			RefreshData(EquippedWeapon);
		}
		else
		{
			RefreshData(nullptr);
		}
	}
}

void UEquipmentSlot::RefreshData(UItemObject* InItem, const int32 ShowNum)
{
	Super::RefreshData(InItem, ShowNum);
	Hint->SetVisibility(ESlateVisibility::Collapsed);
}

void UEquipmentSlot::DoAcquire()
{
	Super::DoAcquire();
}

void UEquipmentSlot::DoStore()
{
	Super::DoStore();
}

void UEquipmentSlot::DoDiscard()
{
	Super::DoDiscard();
}

bool UEquipmentSlot::IsSameSlotItem(UItemObject* DragItem) const
{
	return false;
}
