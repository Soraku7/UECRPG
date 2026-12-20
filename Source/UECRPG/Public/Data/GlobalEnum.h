#pragma once

#include "CoreMinimal.h"
#include "GlobalEnum.generated.h"

UENUM()
enum class EItemType : uint8
{
	All = 0 UMETA(DisplayName = "All"),
	Consumable = 1 UMETA(DisplayName = "Consumable"),
	Weapon = 2 UMETA(DisplayName = "Weapon"),
	Armor = 3 UMETA(DisplayName = "Armor"),
	Prop = 4 UMETA(DisplayName = "Prop"),
	Collectable = 5 UMETA(DisplayName = "Collectable"),
	Quest = 6 UMETA(DisplayName = "Quest"),
	Mundane = 7 UMETA(DisplayName = "Mundane"),
};

ENUM_RANGE_BY_FIRST_AND_LAST(EItemType, EItemType::All, EItemType::Mundane)

UENUM()
enum class EItemQuality : uint8
{
	Poor = 0 UMETA(DisplayName = "Poor"),
	Common = 1 UMETA(DisplayName = "Common"),
	Good = 2 UMETA(DisplayName = "Good"),
	Epic = 3 UMETA(DisplayName = "Epic"),
	Legendary = 4 UMETA(DisplayName = "Legendary"),
};

UENUM(BlueprintType)
enum class EGameStateType : uint8
{
	Normal = 0 UMETA(DisplayName = "Normal"),
	Scenario UMETA(DisplayName = "Scenario"),
	BattlePrePare UMETA(DisplayName = "Battle Prepare"),
	PlayerBattle UMETA(DisplayName = "Player Battle"),
	AIBattle UMETA(DisplayName = "AIBattle"),
	BattleEnd UMETA(DisplayName = "Battle End"),
};

UENUM(BlueprintType)
enum class EFactionType:uint8
{
	Player = 0 UMETA(DisplayName = "Player"),
	Enemy UMETA(DisplayName = "Enemy"),
	NPC UMETA(DisplayName = "NPC"),
	Null UMETA(DisplayName = "Null"),
};

UENUM(BlueprintType)
enum class EArmorType : uint8
{
	Helmet = 0 UMETA(DisplayName = "Helmet"),
	Chest UMETA(DisplayName = "Chest"),
	Belt UMETA(DisplayName = "Belt"),
	Leg UMETA(DisplayName = "Leg"),
	Shoe UMETA(DisplayName = "Shoe"),
	Trinket UMETA(DisplayName = "Trinket"),
	Null UMETA(Hidden)
};

ENUM_RANGE_BY_COUNT(EArmorType, EArmorType::Null)

UENUM(BlueprintType)
enum class EWeaponType : uint8
{
	Pistol = 0 UMETA(DisplayName = "Pistol"),
	Rifle UMETA(DisplayName = "Rifle"),
	SniperRifle UMETA(DisplayName = "SniperRifle"),
	Sword UMETA(DisplayName = "Sword"),
	Null UMETA(Hidden)
};

ENUM_RANGE_BY_COUNT(EWeaponType, EWeaponType::Null)

UENUM(BlueprintType)
enum class EWeaponAtkType: uint8
{
	Range = 0 UMETA(DisplayName = "Range"),
	Close UMETA(DisplayName = "Close"),
	SHand UMETA(DisplayName = "Shand")
};

UENUM(BlueprintType)
enum class EBasicAttributeType : uint8
{
	HP = 0 UMETA(DisplayName = "HP"),
	ARP UMETA(DisplayName = "ARP"),
	AP UMETA(DisplayName = "AP"),
	MP UMETA(DisplayName = "MP"),
};
ENUM_RANGE_BY_FIRST_AND_LAST(EBasicAttributeType, EBasicAttributeType::HP, EBasicAttributeType::MP);

UENUM(BlueprintType)
enum class ECoreAttributeType : uint8
{
	Strength = 0 UMETA(DisplayName = "Strength"),
	Agility UMETA(DisplayName = "Agility"),
	Toughness UMETA(DisplayName = "Toughness"),
	Preception UMETA(DisplayName = "Preception"),
	Willpower UMETA(DisplayName = "Willpower"),
	Intelligence UMETA(DisplayName = "Intelligence"),
	Fellowship UMETA(DisplayName = "Fellowship")
};
ENUM_RANGE_BY_FIRST_AND_LAST(ECoreAttributeType, ECoreAttributeType::Strength, ECoreAttributeType::Fellowship);

UENUM(BlueprintType)
enum class EBattleAttributeType : uint8
{
	Attack = 0 UMETA(DisplayName = "Attack"),
	Defence UMETA(DisplayName = "Defence"),
	Speed UMETA(DisplayName = "Speed"),
	Critical UMETA(DisplayName = "Critical"),
	Hit UMETA(DisplayName = "Hit"),
	Dodge UMETA(DisplayName = "Dodge"),
};
ENUM_RANGE_BY_FIRST_AND_LAST(EBattleAttributeType, EBattleAttributeType::Attack, EBattleAttributeType::Dodge);

