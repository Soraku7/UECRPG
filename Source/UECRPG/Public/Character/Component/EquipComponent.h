// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Interfaces/UnitComponentInterface.h"
#include "EquipComponent.generated.h"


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
	TObjectPtr<ACharacterBase> Owner;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Data", DisplayName = "Armors")
	TMap<EArmorType, TObjectPtr<UArmorObject>> Armors;

public:
	virtual void DoInitialize() override;

	virtual void DoReset() override;

	virtual void DoDispose() override;

	virtual ACharacterBase* GetCompOwner() const override;

	bool AutoEquip(UItemObject* Item);

	void EquipArmor(UArmorObject* Armor, const EArmorType ArmorType);

	FORCEINLINE TMap<EArmorType, TObjectPtr<UArmorObject>> GetArmors() { return Armors; }
};
