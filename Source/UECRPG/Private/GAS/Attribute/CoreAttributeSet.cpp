// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/Attribute/CoreAttributeSet.h"

#include "Data/ItemDataStruct.h"
#include "GAS/Attribute/BattleAttributeSet.h"

UCoreAttributeSet::UCoreAttributeSet()
{
	InitStrength(0);
	InitAgility(0);
	InitToughness(0);
	InitPreception(0);
	InitWillpower(0);
	InitIntelligence(0);
	InitFellowship(0);
}

void UCoreAttributeSet::ReadDataFromTable(const luban::SharedPtr<cfg::Character::CharacterTable>& TbCharacterData)
{
	SetStrength(GetStrength() + TbCharacterData->initAttrCore->strength);
	SetAgility(GetAgility() + TbCharacterData->initAttrCore->agility);
	SetToughness(GetToughness() + TbCharacterData->initAttrCore->toughness);
	SetPreception(GetPreception() + TbCharacterData->initAttrCore->preception);
	SetWillpower(GetWillpower() + TbCharacterData->initAttrCore->willpower);
	SetIntelligence(GetIntelligence() + TbCharacterData->initAttrCore->intelligence);
	SetFellowship(GetFellowship() + TbCharacterData->initAttrCore->fellowship);
}

void UCoreAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);
}

void UCoreAttributeSet::PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue)
{
	Super::PostAttributeChange(Attribute, OldValue, NewValue);

	if (Attribute == GetStrengthAttribute())
	{
		const float OldAttack = GetOwningAbilitySystemComponent()->GetNumericAttribute(
			UBattleAttributeSet::GetAttackAttribute());
		const float NewAttack = OldAttack + (NewValue - OldValue) * 2;
		GetOwningAbilitySystemComponent()->
			SetNumericAttributeBase(UBattleAttributeSet::GetAttackAttribute(), NewAttack);
	}
}

void UCoreAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& EffectData)
{
	Super::PostGameplayEffectExecute(EffectData);
}

void UCoreAttributeSet::GearChange(const FGearData& InGear, const bool bIsWear)
{
	const float Sign = bIsWear ? 1.f : -1.f;

	SetStrength(GetStrength() + InGear.CoreAttrData.Strength * Sign);
	SetAgility(GetAgility() + InGear.CoreAttrData.Agility * Sign);
	SetToughness(GetToughness() + InGear.CoreAttrData.Toughness * Sign);
	SetPreception(GetPreception() + InGear.CoreAttrData.Preception * Sign);
	SetWillpower(GetWillpower() + InGear.CoreAttrData.Willpower * Sign);
	SetIntelligence(GetIntelligence() +
		InGear.CoreAttrData.Intelligence * Sign);
	SetFellowship(GetFellowship() + InGear.CoreAttrData.Fellowship * Sign);
}
