// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/Component/EquipComponent.h"

#include "Character/CharacterBase.h"
#include "Function/GlobalFunc.h"
#include "Item/ArmorObject.h"
#include "Item/ItemObject.h"
#include "Item/WeaponObject.h"
#include "SubSystem/DataSystem.h"
#include "SubSystem/InventorySystem.h"


// Sets default values for this component's properties
UEquipComponent::UEquipComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = false;

	// ...
}

void UEquipComponent::DoInitialize()
{
	Owner = Cast<ACharacterBase>(GetOwner());
	if (!IsValid(Owner))
	{
		return;
	}

	const auto TbCharacterData = UGlobalFunc::GetSubsystem<UDataSystem>()->GetTbCharacterData(Owner->GetCharacterID());
	if (TbCharacterData != nullptr)
	{
		for (const auto GearID : TbCharacterData->initGearList)
		{
			const auto Item = UGlobalFunc::GetSubsystem<UInventorySystem>()->CreateItem(GearID);
			if (IsValid(Item))
			{
				AutoEquip(Item);
			}
		}
	}
}

void UEquipComponent::DoReset()
{
	IUnitComponentInterface::DoReset();
}

void UEquipComponent::DoDispose()
{
	Armors.Empty();
}

ACharacterBase* UEquipComponent::GetCompOwner() const
{
	return IUnitComponentInterface::GetCompOwner();
}

bool UEquipComponent::AutoEquip(UItemObject* Item)
{
	if (Item->IsA(UArmorObject::StaticClass()))
	{
		const auto Armor = Cast<UArmorObject>(Item);
		EquipArmor(Armor, Armor->GetArmorType());
		return true;
	}

	if (Item->IsA(UWeaponObject::StaticClass()))
	{
		const auto Weapon = Cast<UWeaponObject>(Item);
		EquipWeapon(Weapon, 0);
		return true;
	}

	return false;
}

void UEquipComponent::EquipToSlot(UInventorySlot* FromSlot, const UEquipmentSlot* ToSlot)
{
}

void UEquipComponent::UnEquipFromSlot(const UEquipmentSlot* FromSlot)
{
}

void UEquipComponent::EquipArmor(UArmorObject* Armor, const EArmorType ArmorType)
{
	const auto CurSlotArmor = Armors.FindRef(ArmorType);
	if (IsValid(CurSlotArmor))
	{
		UGlobalFunc::GetSubsystem<UInventorySystem>()->AddItem(CurSlotArmor->GetItemID());
		Owner->GearChange(CurSlotArmor->GetGearData(), false);
	}
	Armors.Add(ArmorType, Armor);
	Owner->GearChange(Armor->GetGearData(), true);
	UGlobalFunc::GetSubsystem<UInventorySystem>()->ReduceItem(Armor->GetItemID());
	
	if (OnArmorChangeDelegate.IsBound())
	{
		OnArmorChangeDelegate.Broadcast(true);
	}
}

void UEquipComponent::EquipWeapon(UWeaponObject* Weapon, const uint8 SlotIndex)
{
	const uint8 AnotherSlotIndex = SlotIndex - 1 < 0 ? 1 : SlotIndex - 1;
	const auto CurSlotWeapon = Weapons.FindRef(SlotIndex);
	if (IsValid(CurSlotWeapon))
	{
		UGlobalFunc::GetSubsystem<UInventorySystem>()->AddItem(CurSlotWeapon->GetItemID());
		Owner->GearChange(CurSlotWeapon->GetGearData(), false);

		if (CurSlotWeapon->IsTwoHand())
		{
			Weapons.Remove(AnotherSlotIndex);
		}
	}

	Weapons.Add(SlotIndex, Weapon);
	Owner->GearChange(Weapon->GetGearData());

	if (Weapon->IsTwoHand())
	{
		const auto AnotherSlotWeapon = Weapons.FindRef(AnotherSlotIndex);
		if (IsValid(AnotherSlotWeapon))
		{
			UGlobalFunc::GetSubsystem<UInventorySystem>()->AddItem(AnotherSlotWeapon->GetItemID());
			Owner->GearChange(AnotherSlotWeapon->GetGearData(), false);
		}
		Weapons.Add(AnotherSlotIndex, Weapon);
	}

	UGlobalFunc::GetSubsystem<UInventorySystem>()->ReduceItem(Weapon->GetItemID());
	
	if (OnWeaponChangeDelegate.IsBound())
	{
		OnWeaponChangeDelegate.Broadcast(true);
	}
}

void UEquipComponent::SwapWeapon()
{
}
