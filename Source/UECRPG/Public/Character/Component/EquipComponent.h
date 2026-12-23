// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Interfaces/UnitComponentInterface.h"
#include "EquipComponent.generated.h"

class UEquipmentSlot;
class UInventorySlot;
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FArmorChangeSignature, const bool, bRefreshAttribute);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FWeaponChangeSignature, const bool, bRefreshAttribute);

class UWeaponObject;
class UItemObject;
enum class EArmorType : uint8;
class UArmorObject;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class UECRPG_API UEquipComponent : public UActorComponent, public IUnitComponentInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UEquipComponent();

protected:
	UPROPERTY()
	TObjectPtr<ACharacterBase> Owner;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Data", DisplayName = "Armors")
	TMap<EArmorType, TObjectPtr<UArmorObject>> Armors;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Data", DisplayName = "Weapons")
	TMap<uint8, TObjectPtr<UWeaponObject>> Weapons;

public:
	UPROPERTY(BlueprintAssignable)
	FArmorChangeSignature OnArmorChangeDelegate;

	UPROPERTY(BlueprintAssignable)
	FWeaponChangeSignature OnWeaponChangeDelegate;

public:
	virtual void DoInitialize() override;

	virtual void DoReset() override;

	virtual void DoDispose() override;

	virtual ACharacterBase* GetCompOwner() const override;

	bool AutoEquip(UItemObject* Item);

	void EquipToSlot(UInventorySlot* FromSlot, const UEquipmentSlot* ToSlot);

	void UnEquipFromSlot(const UEquipmentSlot* FromSlot);

	void EquipArmor(UArmorObject* Armor, const EArmorType ArmorType);

	void EquipWeapon(UWeaponObject* Weapon, const uint8 SlotIndex);

	void SwapWeapon();

	FORCEINLINE TMap<EArmorType, TObjectPtr<UArmorObject>> GetArmors() { return Armors; }

	FORCEINLINE TMap<uint8, TObjectPtr<UWeaponObject>> GetWeapons() { return Weapons; }
};
