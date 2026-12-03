#pragma once

#include "CoreMinimal.h"
#include "Function/DataFunc.h"
#include "Luban/Generated/schema.h"
#include "UniversalDataStruct.generated.h"

USTRUCT(BlueprintType)
struct FInfoData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Info", DisplayName = "Name")
	FString Name;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Info", DisplayName = "Description")
	FString Description;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Info", DisplayName = "Icon")
	FString Icon;

	FInfoData() : Name(""), Description(""), Icon("")
	{
	}

	explicit FInfoData(const std::shared_ptr<cfg::Uni::BasicInfo>& TableData) :
		Name(UDataFunc::StdToFString(TableData->name.c_str())),
		Description(UDataFunc::StdToFString(TableData->des.c_str())),
		Icon(UDataFunc::StdToFString(TableData->icon.c_str()))
	{
	}

	static FInfoData Set(const FInfoData InInfo)
	{
		FInfoData Info;
		Info.Name = InInfo.Name;
		Info.Description = InInfo.Description;
		Info.Icon = InInfo.Icon;
		return Info;
	}
};

USTRUCT(BlueprintType)
struct FBasicAttrData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Basic Attribute", DisplayName = "Hp")
	float HP;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Basic Attribute", DisplayName = "Armor")
	float ARP;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Basic Attribute", DisplayName = "AP")
	float AP;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Basic Attribute", DisplayName = "MP")
	float MP;

	FBasicAttrData() : HP(0.0f), ARP(0.0f), AP(0.0f), MP(0.0f)
	{
	}

	explicit FBasicAttrData(const std::shared_ptr<cfg::Attr::Basic>& TableData) : HP(TableData->hp),
		ARP(TableData->arp), AP(TableData->ap), MP(TableData->mp)
	{
	}

	static FBasicAttrData Set(const FBasicAttrData InAttrData)
	{
		FBasicAttrData Attr;
		Attr.HP = InAttrData.HP;
		Attr.ARP = InAttrData.ARP;
		Attr.AP = InAttrData.AP;
		Attr.MP = InAttrData.MP;

		return Attr;
	}

	void Add(const FBasicAttrData& InAttrData, const float Multiplier)
	{
		HP += InAttrData.HP * Multiplier;
		ARP += InAttrData.ARP * Multiplier;
		AP += InAttrData.AP * Multiplier;
		MP += InAttrData.MP * Multiplier;
	}

	TMap<FString, float> GetNonZeroProperties() const
	{
		TMap<FString, float> Result;

		for (TFieldIterator<FProperty> PropIt(StaticStruct()); PropIt; ++PropIt)
		{
			FProperty* Property = *PropIt;
			if (const FFloatProperty* FloatProperty = CastField<FFloatProperty>(Property))
			{
				const float Value = FloatProperty->GetPropertyValue_InContainer(this);
				if (!FMath::IsNearlyZero(Value, 0.01f))
				{
					Result.Add(Property->GetName(), Value);
				}
			}
		}

		return Result;
	}
};

USTRUCT(BlueprintType)
struct FCoreAttrData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Core Attribute", DisplayName = "Strength")
	float Strength;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Core Attribute", DisplayName = "Agility")
	float Agility;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Core Attribute", DisplayName = "Toughness")
	float Toughness;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Core Attribute", DisplayName = "Preception")
	float Preception;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Core Attribute", DisplayName = "Willpower")
	float Willpower;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Core Attribute", DisplayName = "Intelligence")
	float Intelligence;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Core Attribute", DisplayName = "Fellowship")
	float Fellowship;

	FCoreAttrData() : Strength(0.0f), Agility(0.0f), Toughness(0.0f), Preception(0.0f), Willpower(0.0f),
	                  Intelligence(0.0f), Fellowship(0.0f)
	{
	}

	explicit FCoreAttrData(const std::shared_ptr<cfg::Attr::Core>& TableData) : Strength(TableData->strength),
		Agility(TableData->agility), Toughness(TableData->toughness), Preception(TableData->preception),
		Willpower(TableData->willpower), Intelligence(TableData->intelligence), Fellowship(TableData->fellowship)
	{
	}

	static FCoreAttrData Set(const FCoreAttrData InAttrData)
	{
		FCoreAttrData Attr;
		Attr.Strength = InAttrData.Strength;
		Attr.Agility = InAttrData.Agility;
		Attr.Toughness = InAttrData.Toughness;
		Attr.Preception = InAttrData.Preception;
		Attr.Willpower = InAttrData.Willpower;
		Attr.Intelligence = InAttrData.Intelligence;
		Attr.Fellowship = InAttrData.Fellowship;

		return Attr;
	}

	void Add(const FCoreAttrData& InAttrData, const float Multiplier)
	{
		Strength += InAttrData.Strength * Multiplier;
		Agility += InAttrData.Agility * Multiplier;
		Toughness += InAttrData.Toughness * Multiplier;
		Preception += InAttrData.Preception * Multiplier;
		Intelligence += InAttrData.Preception * Multiplier;
		Willpower += InAttrData.Willpower * Multiplier;
		Intelligence += InAttrData.Intelligence * Multiplier;
		Fellowship += InAttrData.Fellowship * Multiplier;
	}

	TMap<FString, float> GetNonZeroProperties() const
	{
		TMap<FString, float> Result;

		for (TFieldIterator<FProperty> PropIt(StaticStruct()); PropIt; ++PropIt)
		{
			FProperty* Property = *PropIt;
			if (const FFloatProperty* FloatProperty = CastField<FFloatProperty>(Property))
			{
				const float Value = FloatProperty->GetPropertyValue_InContainer(this);
				if (!FMath::IsNearlyZero(Value, 0.01f))
				{
					Result.Add(Property->GetName(), Value);
				}
			}
		}

		return Result;
	}
};

USTRUCT(BlueprintType)
struct FBattleAttrData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Battle Attribute", DisplayName = "Strength")
	float Attack;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Battle Attribute", DisplayName = "Defence")
	float Defence;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Battle Attribute", DisplayName = "Speed")
	float Speed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Battle Attribute", DisplayName = "Critical")
	float Critical;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Battle Attribute", DisplayName = "Hit")
	float Hit;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Battle Attribute", DisplayName = "Dodge")
	float Dodge;


	FBattleAttrData() : Attack(0.0f), Defence(0.0f), Speed(0.0f), Critical(0.0f), Hit(0.0f),
	                    Dodge(0.0f)
	{
	}

	explicit FBattleAttrData(const std::shared_ptr<cfg::Attr::Battle>& TableData) : Attack(TableData->attack),
		Defence(TableData->defence), Speed(TableData->speed), Critical(TableData->critical),
		Hit(TableData->hit), Dodge(TableData->dodge)
	{
	}

	static FBattleAttrData Set(const FBattleAttrData InAttrData)
	{
		FBattleAttrData Attr;
		Attr.Attack = InAttrData.Attack;
		Attr.Defence = InAttrData.Defence;
		Attr.Speed = InAttrData.Speed;
		Attr.Critical = InAttrData.Critical;
		Attr.Hit = InAttrData.Hit;
		Attr.Dodge = InAttrData.Dodge;

		return Attr;
	}

	void Add(const FBattleAttrData& InAttrData, const float Multiplier)
	{
		Attack += InAttrData.Attack * Multiplier;
		Defence += InAttrData.Defence * Multiplier;
		Speed += InAttrData.Speed * Multiplier;
		Critical += InAttrData.Critical * Multiplier;
		Hit += InAttrData.Hit * Multiplier;
		Dodge += InAttrData.Dodge * Multiplier;
	}

	TMap<FString, float> GetNonZeroProperties() const
	{
		TMap<FString, float> Result;

		for (TFieldIterator<FProperty> PropIt(StaticStruct()); PropIt; ++PropIt)
		{
			FProperty* Property = *PropIt;
			if (const FFloatProperty* FloatProperty = CastField<FFloatProperty>(Property))
			{
				const float Value = FloatProperty->GetPropertyValue_InContainer(this);
				if (!FMath::IsNearlyZero(Value, 0.01f))
				{
					Result.Add(Property->GetName(), Value);
				}
			}
		}

		return Result;
	}
};
