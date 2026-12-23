// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UI/UIBase.h"
#include "CharacterUI.generated.h"

class ACharacterBase;
class UButton;
class UWrapBox;
class UVerticalBox;
class UTextBlock;
class UEquipmentSlot;
/**
 * 
 */
UCLASS()
class UECRPG_API UCharacterUI : public UUIBase
{
	GENERATED_BODY()

protected:
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UEquipmentSlot> UEquipmentSlotClass;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> CharacterName;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UVerticalBox> BasicAttributeBox;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UVerticalBox> CoreAttributeBox;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UVerticalBox> BattleAttributeBox;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWrapBox> EquipmentPanel;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UWrapBox> WeaponPanel;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> CloseButton;

protected:
	UPROPERTY()
	TObjectPtr<ACharacterBase> CurCharacter;

	UPROPERTY()
	TMap<FString, TObjectPtr<UTextBlock>> AttributeItemMap;

	UPROPERTY()
	TMap<uint8, TObjectPtr<UEquipmentSlot>> BattleItemMap;

	UPROPERTY()
	TArray<TObjectPtr<UEquipmentSlot>> WeaponSlots;
	
	UPROPERTY()
	TMap<uint8, UEquipmentSlot*> ArmorSlots;

protected:
	virtual void NativeOnInitialized() override;

	virtual void BindDelegates() override;

	virtual void UnBindDelegates() override;

public:
	virtual void DoLoad() override;

	virtual void DoUnload() override;

protected:
	UFUNCTION()
	void RefreshCharacterData(ACharacterBase* InCharacter);

	UFUNCTION()
	void RefreshArmor(const bool bRefreshAttribute);

	UFUNCTION()
	void RefreshWeapon(const bool bRefreshAttribute);

	void RefreshAttribute();

private:
	UTextBlock* AddNewText();
};
