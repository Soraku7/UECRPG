// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/Attribute/BattleAttributeSet.h"

#include "Data/ItemDataStruct.h"

UBattleAttributeSet::UBattleAttributeSet()
{
	InitAttack(0);
	InitDefence(0);
	InitSpeed(0);
	InitCritical(0);
	InitHit(0);
	InitDodge(0);
}

void UBattleAttributeSet::ReadDataFromTable(const luban::SharedPtr<cfg::Character::CharacterTable>& TbCharacterData)
{
	SetAttack(GetAttack() + TbCharacterData->initAttrBattle->attack);
	SetDefence(GetDefence() + TbCharacterData->initAttrBattle->defence);
	SetSpeed(GetSpeed() + TbCharacterData->initAttrBattle->speed);
	SetCritical(GetCritical() + TbCharacterData->initAttrBattle->critical);
	SetHit(GetHit() + TbCharacterData->initAttrBattle->hit);
	SetDodge(GetDodge() + TbCharacterData->initAttrBattle->dodge);
}

void UBattleAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);
}

void UBattleAttributeSet::PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue)
{
	Super::PostAttributeChange(Attribute, OldValue, NewValue);
}

void UBattleAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& EffectData)
{
	Super::PostGameplayEffectExecute(EffectData);
}

void UBattleAttributeSet::GearChange(const FGearData& InGear, const bool bIsWear)
{
	const float Sign = bIsWear ? 1.f : -1.f;

	SetAttack(GetAttack() + InGear.BattleAttrData.Attack * Sign);
	SetDefence(GetDefence() + InGear.BattleAttrData.Defence * Sign);
	SetSpeed(GetSpeed() + InGear.BattleAttrData.Speed * Sign);
	SetCritical(GetCritical() + InGear.BattleAttrData.Critical * Sign);
	SetHit(GetHit() + InGear.BattleAttrData.Hit * Sign);
	SetDodge(GetDodge() + InGear.BattleAttrData.Dodge * Sign);
}
