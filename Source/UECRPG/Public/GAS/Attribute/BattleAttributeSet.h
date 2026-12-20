// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AttributeSetBase.h"
#include "Data/GlobalEnum.h"
#include "BattleAttributeSet.generated.h"
//
// #define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
// 	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, ClassName) \
// 	GAMEPLAYATTRIBUTE_VALUE_GETTER(ClassName) \
// 	GAMEPLAYATTRIBUTE_VALUE_SETTER(ClassName) \
// 	GAMEPLAYATTRIBUTE_VALUE_INITTER(ClassName)

/**
 * 
 */
UCLASS()
class UECRPG_API UBattleAttributeSet : public UAttributeSetBase
{
	GENERATED_BODY()

public:
	UBattleAttributeSet();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Attribute", DisplayName = "Attack")
	FGameplayAttributeData Attack;
	ATTRIBUTE_ACCESSORS_BASIC(UBattleAttributeSet, Attack);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Attribute", DisplayName = "Defence")
	FGameplayAttributeData Defence;
	ATTRIBUTE_ACCESSORS_BASIC(UBattleAttributeSet, Defence);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Attribute", DisplayName = "Speed")
	FGameplayAttributeData Speed;
	ATTRIBUTE_ACCESSORS_BASIC(UBattleAttributeSet, Speed);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Attribute", DisplayName = "Critical")
	FGameplayAttributeData Critical;
	ATTRIBUTE_ACCESSORS_BASIC(UBattleAttributeSet, Critical);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Attribute ", DisplayName = "Hit")
	FGameplayAttributeData Hit;
	ATTRIBUTE_ACCESSORS_BASIC(UBattleAttributeSet, Hit);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Attribute", DisplayName = "Dodge")
	FGameplayAttributeData Dodge;
	ATTRIBUTE_ACCESSORS_BASIC(UBattleAttributeSet, Dodge);

public:
	virtual void ReadDataFromTable(const luban::SharedPtr<cfg::Character::CharacterTable>& TbCharacterData) override;

	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;

	virtual void PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue) override;

	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& EffectData) override;

	virtual void GearChange(const FGearData& InGear, const bool bIsWear = true) override;

	UFUNCTION(BlueprintCallable, Category="Attribute")
	FORCEINLINE float GetAttributeValue(const EBattleAttributeType AttributeType) const
	{
		switch (AttributeType)
		{
			case EBattleAttributeType::Attack:
				return GetAttack();
			case EBattleAttributeType::Defence:
				return GetDefence();
			case EBattleAttributeType::Speed:
				return GetSpeed();
			case EBattleAttributeType::Critical:
				return GetCritical();
			case EBattleAttributeType::Hit:
				return GetHit();
			case EBattleAttributeType::Dodge:
				return GetDodge();
			default:
				return 0.0f;
		}
	};
};
