// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "Data/CharacterDataStruct.h"
#include "Data/GlobalEnum.h"
#include "GameFramework/Character.h"
#include "CharacterBase.generated.h"

struct FGearData;
class UAttributeSetBase;
class UCoreAttributeSet;
class UBattleAttributeSet;
class UEquipComponent;
class UAbilityComponent;
class UBasicAttributeSet;
class UAttributeHandleComponent;
enum class EFactionType : uint8;

UCLASS()
class UECRPG_API ACharacterBase : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ACharacterBase();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Config", DisplayName = "Character ID")
	FString CharacterID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Config", DisplayName = "Character Faction")
	EFactionType Faction = EFactionType::NPC;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Config", DisplayName = "Character InfoData")
	FCharacterInfoData CharacterInfoData;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UAttributeHandleComponent> CharacterHandleComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UAbilityComponent> AbilityComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UEquipComponent> EquipComponent;

	UPROPERTY()
	TObjectPtr<UBattleAttributeSet> BattleAttribute;

	UPROPERTY()
	TObjectPtr<UBasicAttributeSet> BasicAttribute;

	UPROPERTY()
	TObjectPtr<UCoreAttributeSet> CoreAttribute;

	UPROPERTY()
	TArray<TObjectPtr<UAttributeSetBase>> OwnedAttributeSets;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void InitializeData();

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	void GearChange(const FGearData& InGear, const bool bIsWear = true);

	UFUNCTION(BlueprintCallable)
	FORCEINLINE FString GetCharacterID() const { return CharacterID; }

	UFUNCTION(BlueprintCallable)
	FORCEINLINE FCharacterInfoData GetCharacterInfoData() const { return CharacterInfoData; }

	UFUNCTION(BlueprintCallable)
	FORCEINLINE EFactionType GetFaction() const { return Faction; }

	UFUNCTION(BlueprintCallable)
	FORCEINLINE UAttributeHandleComponent* GetCharacterHandleComponent() const { return CharacterHandleComponent; }

	UFUNCTION(BlueprintCallable)
	FORCEINLINE UAbilityComponent* GetAbilityComponent() const { return AbilityComponent; }

	FORCEINLINE UEquipComponent* GetEquipComponent() const { return EquipComponent; }
};
