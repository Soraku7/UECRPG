// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Character/CharacterUI.h"
#include "UI/Character/EquipmentSlot.h"

#include "Character/CharacterBase.h"
#include "Character/Component/EquipComponent.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "Components/WrapBox.h"
#include "Data/GlobalEnum.h"
#include "Function/DataFunc.h"
#include "Function/GlobalFunc.h"
#include "GAS/Attribute/BasicAttributeSet.h"
#include "GAS/Attribute/BattleAttributeSet.h"
#include "GAS/Attribute/CoreAttributeSet.h"

void UCharacterUI::NativeOnInitialized()
{
	for (const EBasicAttributeType AttributeType : TEnumRange<EBasicAttributeType>())
	{
		const auto AttributeItem = AddNewText();
		BasicAttributeBox->AddChild(AttributeItem);
		AttributeItemMap.Add(UDataFunc::GetEnumName(AttributeType), AttributeItem);
	}

	for (const ECoreAttributeType AttributeType : TEnumRange<ECoreAttributeType>())
	{
		const auto AttributeItem = AddNewText();
		CoreAttributeBox->AddChild(AttributeItem);
		AttributeItemMap.Add(UDataFunc::GetEnumName(AttributeType), AttributeItem);
	}

	for (const EBattleAttributeType AttributeType : TEnumRange<EBattleAttributeType>())
	{
		const auto AttributeItem = AddNewText();
		BattleAttributeBox->AddChild(AttributeItem);
		AttributeItemMap.Add(UDataFunc::GetEnumName(AttributeType), AttributeItem);
	}

	for (const EArmorType ArmorType : TEnumRange<EArmorType>())
	{
		const auto ArmorSlotItem = CreateWidget<UEquipmentSlot>(this, UEquipmentSlotClass);
		EquipmentPanel->AddChild(ArmorSlotItem);
		ArmorSlotItem->RefreshData(nullptr);
		ArmorSlotItem->SetParent(this);

		uint8 Index = static_cast<uint8>(ArmorType);
		ArmorSlotItem->SetSlotInfo(EItemType::Armor, Index);
		ArmorSlots.Add(Index, ArmorSlotItem);
	}

	for (uint8 i = 0; i < 2; i++)
	{
		const auto WeaponSlotItem = CreateWidget<UEquipmentSlot>(this, UEquipmentSlotClass);
		WeaponPanel->AddChild(WeaponSlotItem);
		WeaponSlotItem->RefreshData(nullptr);
		WeaponSlotItem->SetParent(this);

		WeaponSlotItem->SetSlotInfo(EItemType::Weapon, i);
		WeaponSlots.Add(WeaponSlotItem);
	}

	Super::NativeOnInitialized();
}

void UCharacterUI::BindDelegates()
{
	CloseButton->OnClicked.AddDynamic(this, &UCharacterUI::DoCloseAction);
}

void UCharacterUI::UnBindDelegates()
{
	Super::UnBindDelegates();
}

void UCharacterUI::DoLoad()
{
	Super::DoLoad();
	RefreshCharacterData(UGlobalFunc::GetPlayerController()->GetCurCharacter());
}

void UCharacterUI::DoUnload()
{
	Super::DoUnload();
	CurCharacter = nullptr;
}

void UCharacterUI::RefreshCharacterData(ACharacterBase* InCharacter)
{
	if (!IsValid(InCharacter) || CurCharacter == InCharacter)
	{
		return;
	}

	CurCharacter = InCharacter;
	CharacterName->SetText(FText::FromString(CurCharacter->GetCharacterInfoData().InfoData.Name));

	RefreshArmor(false);
	RefreshWeapon(false);

	RefreshAttribute();

	const auto EquipComponent = CurCharacter->GetEquipComponent();
	if (IsValid(EquipComponent))
	{
		EquipComponent->OnArmorChangeDelegate.Clear();
		EquipComponent->OnWeaponChangeDelegate.Clear();
		EquipComponent->OnArmorChangeDelegate.AddDynamic(this, &UCharacterUI::RefreshArmor);
		EquipComponent->OnWeaponChangeDelegate.AddDynamic(this, &UCharacterUI::RefreshWeapon);
	}
}

void UCharacterUI::RefreshArmor(const bool bRefreshAttribute)
{
	if (!IsValid(CurCharacter))
	{
		return;
	}

	for (const auto ArmorSlot : ArmorSlots)
	{
		ArmorSlot.Value->RefreshEquipInfo(CurCharacter->GetEquipComponent());
	}

	if (bRefreshAttribute)
	{
		RefreshAttribute();
	}
}

void UCharacterUI::RefreshWeapon(const bool bRefreshAttribute)
{
	if (!IsValid(CurCharacter))
	{
		return;
	}
	
	for (uint8 i = 0 ; i < 2; i++)
	{
		WeaponSlots[i]->RefreshEquipInfo(CurCharacter->GetEquipComponent());
	}
	
	if (bRefreshAttribute)
	{
		RefreshAttribute();
	}
}

void UCharacterUI::RefreshAttribute()
{
	if (!IsValid(CurCharacter))
	{
		return;
	}

	const auto BasicAttributeSet = Cast<UBasicAttributeSet>(
		CurCharacter->GetAbilitySystemComponent()->GetAttributeSet(UBasicAttributeSet::StaticClass()));

	for (const EBasicAttributeType AttributeType : TEnumRange<EBasicAttributeType>())
	{
		AttributeItemMap[UDataFunc::GetEnumName(AttributeType)]->SetText(FText::Format(
			NSLOCTEXT("Common", "Attribute", "{0} : {1}"),
			FText::FromString(UGlobalFunc::GetLocalNameByEnum(AttributeType)),
			BasicAttributeSet->GetAttributeValue(AttributeType)));
	}

	const auto CoreAttributeSet = Cast<UCoreAttributeSet>(
		CurCharacter->GetAbilitySystemComponent()->GetAttributeSet(UCoreAttributeSet::StaticClass()));

	for (const ECoreAttributeType AttributeType : TEnumRange<ECoreAttributeType>())
	{
		AttributeItemMap[UDataFunc::GetEnumName(AttributeType)]->SetText(FText::Format(
			NSLOCTEXT("Common", "Attribute", "{0} : {1}"),
			FText::FromString(UGlobalFunc::GetLocalNameByEnum(AttributeType)),
			CoreAttributeSet->GetAttributeValue(AttributeType)));
	}


	const auto EBattleAttributeSet = Cast<UBattleAttributeSet>(
		CurCharacter->GetAbilitySystemComponent()->GetAttributeSet(UBattleAttributeSet::StaticClass()));

	for (const EBattleAttributeType AttributeType : TEnumRange<EBattleAttributeType>())
	{
		AttributeItemMap[UDataFunc::GetEnumName(AttributeType)]->SetText(FText::Format(
			NSLOCTEXT("Common", "Attribute", "{0} : {1}"),
			FText::FromString(UGlobalFunc::GetLocalNameByEnum(AttributeType)),
			EBattleAttributeSet->GetAttributeValue(AttributeType)));
	}
}

UTextBlock* UCharacterUI::AddNewText()
{
	UTextBlock* Text = NewObject<UTextBlock>(this);

	FSlateFontInfo FontInfo = Text->GetFont();
	FontInfo.Size = 15;
	Text->SetFont(FontInfo);

	if (const auto TextSlot = Cast<UVerticalBoxSlot>(Text->Slot))
	{
		TextSlot->SetPadding(FMargin(0.0f, 2.0f, 0.0f, 2.0f));
	}

	return Text;
}
