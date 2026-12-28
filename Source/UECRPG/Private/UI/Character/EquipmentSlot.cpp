// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Character/EquipmentSlot.h"

#include "Character/CharacterBase.h"
#include "Character/Component/EquipComponent.h"
#include "Components/Image.h"
#include "Function/GlobalFunc.h"
#include "Item/ArmorObject.h"
#include "Item/WeaponObject.h"
#include "SubSystem/InventorySystem.h"
#include "UI/Inventory/ItemDragDropOperation.h"

void UEquipmentSlot::NativeOnDragEnter(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent,
                                       UDragDropOperation* InOperation)
{
	Super::NativeOnDragEnter(InGeometry, InDragDropEvent, InOperation);
	const auto DragOperation = Cast<UItemDragDropOperation>(InOperation);
	if (IsValid(DragOperation))
	{
		bDragIsSameSlot = IsSameSlotItem(DragOperation->InventoryItem->GetItem());
		bIsDragSelf = Item == DragOperation->InventoryItem->GetItem();
		if (!bIsDragSelf)
		{
			Hint->SetVisibility(ESlateVisibility::Visible);
			Hint->SetBrushTintColor(bDragIsSameSlot ? FLinearColor::Green : FLinearColor::Red);
		}
	}
	else
	{
		bDragIsSameSlot = false;
		Hint->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UEquipmentSlot::NativeOnDragLeave(const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	Super::NativeOnDragLeave(InDragDropEvent, InOperation);

	bDragIsSameSlot = false;
	Hint->SetVisibility(ESlateVisibility::Collapsed);
}

bool UEquipmentSlot::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent,
                                  UDragDropOperation* InOperation)
{
	Hint->SetVisibility(ESlateVisibility::Collapsed);

	const auto DragOperation = Cast<UItemDragDropOperation>(InOperation);
	if (IsValid(DragOperation))
	{
		if (bDragIsSameSlot && !bIsDragSelf)
		{
			UGlobalFunc::GetPlayerController()->GetCurCharacter()->GetEquipComponent()->EquipToSlot(
				DragOperation->InventoryItem, this);
			UGlobalFunc::GetSubsystem<UInventorySystem>()->BroadcastOnDragStatus(false);
			return true;
		}
	}
	return false;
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
	UGlobalFunc::GetSubsystem<UInventorySystem>()->AddItem(Item->GetItemID());
	EquipComponent->UnEquipFromSlot(this);
}

void UEquipmentSlot::DoStore()
{
	UGlobalFunc::GetSubsystem<UInventorySystem>()->BroadcastItemCollect(Item->GetItemID(), ItemNum);
	EquipComponent->UnEquipFromSlot(this);
}

void UEquipmentSlot::DoDiscard()
{
	EquipComponent->UnEquipFromSlot(this);
}

bool UEquipmentSlot::IsSameSlotItem(UItemObject* DragItem) const
{
	if(DragItem->GetData().ItemType != SlotType)
	{
		return false;
	}
	if(DragItem->GetData().ItemType == EItemType::Armor)
	{
		const auto DragArmor = Cast<UArmorObject>(DragItem);
		if (static_cast<EArmorType>(SlotIndex) != DragArmor->GetArmorType())
		{
			return false;
		}
	}
	return true;
}
