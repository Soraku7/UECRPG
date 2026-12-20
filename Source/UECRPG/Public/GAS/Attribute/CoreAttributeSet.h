// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AttributeSetBase.h"
#include "Data/GlobalEnum.h"
#include "CoreAttributeSet.generated.h"

/**
 * 
 */
UCLASS()
class UECRPG_API UCoreAttributeSet : public UAttributeSetBase
{
	GENERATED_BODY()

public:
	UCoreAttributeSet();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = AttributeSet, DisplayName="Strength")
	FGameplayAttributeData Strength;
	ATTRIBUTE_ACCESSORS_BASIC(UCoreAttributeSet, Strength);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = AttributeSet, DisplayName="Agility")
	FGameplayAttributeData Agility;
	ATTRIBUTE_ACCESSORS_BASIC(UCoreAttributeSet, Agility);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = AttributeSet, DisplayName="Toughness")
	FGameplayAttributeData Toughness;
	ATTRIBUTE_ACCESSORS_BASIC(UCoreAttributeSet, Toughness);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = AttributeSet, DisplayName="Preception")
	FGameplayAttributeData Preception;
	ATTRIBUTE_ACCESSORS_BASIC(UCoreAttributeSet, Preception);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = AttributeSet, DisplayName="WillPower")
	FGameplayAttributeData Willpower;
	ATTRIBUTE_ACCESSORS_BASIC(UCoreAttributeSet, Willpower);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = AttributeSet, DisplayName="Intelligence")
	FGameplayAttributeData Intelligence;
	ATTRIBUTE_ACCESSORS_BASIC(UCoreAttributeSet, Intelligence);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = AttributeSet, DisplayName="Fellowship")
	FGameplayAttributeData Fellowship;
	ATTRIBUTE_ACCESSORS_BASIC(UCoreAttributeSet, Fellowship);

public:
	virtual void ReadDataFromTable(const luban::SharedPtr<cfg::Character::CharacterTable>& TbCharacterData) override;

	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;

	virtual void PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue) override;

	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& EffectData) override;

	virtual void GearChange(const FGearData& InGear, const bool bIsWear = true) override;

	UFUNCTION(BlueprintCallable, Category="Attribute")
	FORCEINLINE float GetAttributeValue(const ECoreAttributeType AttributeType) const
	{
		switch (AttributeType)
		{
			case ECoreAttributeType::Strength:
				return GetStrength();
			case ECoreAttributeType::Agility:
				return GetAgility();
			case ECoreAttributeType::Toughness:
				return GetToughness();
			case ECoreAttributeType::Preception:
				return GetPreception();
			case ECoreAttributeType::Willpower:
				return GetWillpower();
			case ECoreAttributeType::Intelligence:
				return GetIntelligence();
			case ECoreAttributeType::Fellowship:
				return GetFellowship();
			default:
				return 0.0f;
		}
	};
};
