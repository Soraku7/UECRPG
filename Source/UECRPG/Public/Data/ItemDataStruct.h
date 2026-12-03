#pragma once

#include "CoreMinimal.h"
#include "GlobalEnum.h"
#include "UniversalDataStruct.h"
#include "Luban/Generated/schema.h"
#include "ItemDataStruct.generated.h"

USTRUCT(BlueprintType)
struct FItemData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item", DisplayName = "Type")
	EItemType ItemType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item", DisplayName = "Quality")
	EItemQuality ItemQuality;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item", DisplayName = "Weight")
	float Weight;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item", DisplayName = "Buy Price")
	float BuyPrice;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item", DisplayName = "Sell Price")
	float SellPrice;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item", DisplayName = "Stackable")
	bool bIsStackable;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item", DisplayName = "Max Stack")
	int MaxStack;

	FItemData() : ItemType(EItemType::All), ItemQuality(EItemQuality::Poor),
	              Weight(0), BuyPrice(0), SellPrice(0), bIsStackable(false), MaxStack(0)
	{
	}

	explicit FItemData(const luban::SharedPtr<cfg::Item::ItemData>& TableData) :
		ItemType(static_cast<EItemType>(TableData->type)),
		ItemQuality(static_cast<EItemQuality>(TableData->quality)),
		Weight(TableData->weight), BuyPrice(TableData->buy), SellPrice(TableData->sell),
		bIsStackable(TableData->stackable),
		MaxStack(TableData->maxStack)
	{
	}

	static FItemData Set(const FItemData& InItemData)
	{
		FItemData Item;
		Item.ItemType = InItemData.ItemType;
		Item.ItemQuality = InItemData.ItemQuality;
		Item.Weight = InItemData.Weight;
		Item.BuyPrice = InItemData.BuyPrice;
		Item.SellPrice = InItemData.SellPrice;
		Item.bIsStackable = InItemData.bIsStackable;
		Item.MaxStack = InItemData.MaxStack;
		return Item;
	}
};

USTRUCT(BlueprintType)
struct FItemPack
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ItemPack", DisplayName = "ID")
	int32 ItemID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ItemPack", DisplayName = "Num")
	int32 Num;

	FItemPack() : ItemID(0), Num(0)
	{
	}
};

USTRUCT(BlueprintType)
struct FGearData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ItemData", DisplayName = "Level")
	int32 Level;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ItemData", DisplayName = "Request Level")
	int32 LevelR;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ItemData", DisplayName = "Model Path")
	FString Model;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ItemData", DisplayName = "Socket Name")
	FString Socket;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ItemData", DisplayName = "IdleAnimTag")
	FString IdleAnimTag;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ItemData", DisplayName = "BasicAttrData")
	FBasicAttrData BasicAttrData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ItemData", DisplayName = "CoreAttrData")
	FCoreAttrData CoreAttrData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ItemData", DisplayName = "Request CoreAttrData")
	FCoreAttrData CoreAttrR;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ItemData", DisplayName = "BattleAttrData")
	FBattleAttrData BattleAttrData;

	FGearData() : Level(0), LevelR(0), Model(""), Socket(""), IdleAnimTag("")
	{
	}

	explicit FGearData(const std::shared_ptr<cfg::Item::WeaponTable>& TableData) : Level(TableData->level),
		LevelR(TableData->levelR),
		Model(UDataFunc::StdToFString(TableData->model)), Socket(UDataFunc::StdToFString(TableData->socket)),
		IdleAnimTag(UDataFunc::StdToFString(TableData->idleAnimTag)),
		BasicAttrData(FBasicAttrData(TableData->attrBasic)), CoreAttrData(FCoreAttrData(TableData->attrCore)),
		CoreAttrR(FCoreAttrData(TableData->attrCoreR))
	{
	}

	explicit FGearData(const std::shared_ptr<cfg::Item::ArmorTable>& TableData) : Level(TableData->level),
		LevelR(TableData->levelR),
		Model(""), Socket(""),
		BasicAttrData(FBasicAttrData(TableData->attrBasic)), CoreAttrData(FCoreAttrData(TableData->attrCore)),
		CoreAttrR(FCoreAttrData(TableData->attrCoreR))
	{
	}
};
