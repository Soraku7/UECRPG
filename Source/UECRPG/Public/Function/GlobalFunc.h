// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CRPGGameState.h"
#include "UECRPGGameMode.h"
#include "UECRPGPlayerController.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "SubSystem/DataSystem.h"
#include "GlobalFunc.generated.h"

class AUECRPGGameMode;
class UGameplayStatics;
class ACRPGGameState;
class AUECRPGPlayerController;
/**
 * 
 */
UCLASS()
class UECRPG_API UGlobalFunc : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	template <typename TargetClass = UGameInstanceSubsystem>
	static TargetClass* GetSubsystem()
	{
		static TWeakObjectPtr<TargetClass> CachedSubSystem;

		if (CachedSubSystem.IsValid())
		{
			return CachedSubSystem.Get();
		}

		if (!GEngine || !GEngine->GameViewport)
		{
			return nullptr;
		}

		const auto World = GEngine->GameViewport->GetWorld();
		if (!IsValid(World))
		{
			return nullptr;
		}

		const auto GameInstance = World->GetGameInstance();
		if (!IsValid(GameInstance))
		{
			return nullptr;
		}

		TargetClass* Subsystem = GameInstance->GetSubsystem<TargetClass>();
		CachedSubSystem = Subsystem;
		return Subsystem;
	}

	static UTexture2D* GetCachedIcon(const FString& IconName)
	{
		static TMap<FString, TWeakObjectPtr<UTexture2D>> CachedIcons;

		if (!CachedIcons.Contains(IconName))
		{
			const auto IconResource = LoadObject<UTexture2D>(nullptr, *IconName);
			if (IsValid(IconResource))
			{
				CachedIcons.Add(IconName, IconResource);
				return IconResource;
			}
			return nullptr;
		}
		return CachedIcons[IconName].Get();
	}

	UFUNCTION(BlueprintCallable, Category = "GlobalFunc")
	static AUECRPGPlayerController* GetPlayerController()
	{
		static TWeakObjectPtr<AUECRPGPlayerController> CachedController;
		if (CachedController.IsValid())
		{
			UE_LOG(LogTemp, Warning, TEXT("has cached %s"), *CachedController->GetClass()->GetName());
			return CachedController.Get();
		}

		if (!GEngine || !GEngine->GameViewport)
			return nullptr;

		const auto World = GEngine->GameViewport->GetWorld();

		if (!IsValid(World))
			return nullptr;

		const auto PlayerController = Cast<AUECRPGPlayerController>(World->GetFirstPlayerController());
		CachedController = PlayerController;
		return PlayerController;
	}

	static ACRPGGameState* GetGameState()
	{
		static TWeakObjectPtr<ACRPGGameState> CachedGameState;

		if (CachedGameState.IsValid())
		{
			return CachedGameState.Get();
		}

		if (!GEngine || !GEngine->GameViewport)
			return nullptr;

		const auto World = GEngine->GameViewport->GetWorld();
		if (!IsValid(World))
			return nullptr;

		const auto GameState = Cast<ACRPGGameState>(UGameplayStatics::GetGameState(World));
		CachedGameState = GameState;
		return GameState;
	}

	UFUNCTION(BlueprintCallable, Category = "GlobalFunc")
	static void SetGameStateType(const EGameStateType Type)
	{
		if (const auto GameState = GetGameState(); IsValid(GameState))
		{
			GameState->SetGameStateType(Type);
		}
	}

	static EGameStateType GetGameStateType(EGameStateType& Type)
	{
		if (const auto GameState = GetGameState(); IsValid(GameState))
		{
			return GameState->GetGameStateType();
		}
		return EGameStateType::Normal;
	}

	UFUNCTION(BlueprintCallable, Category = "GlobalFunc")
	static AUECRPGGameMode* GetGameMode()
	{
		static TWeakObjectPtr<AUECRPGGameMode> CachedGameMode;
		if (CachedGameMode.IsValid())
		{
			return CachedGameMode.Get();
		}

		if (!GEngine || !GEngine->GameViewport)
		{
			return nullptr;
		}

		const auto World = GEngine->GameViewport->GetWorld();
		if (!IsValid(World))
		{
			return nullptr;
		}

		const auto GameMode = Cast<AUECRPGGameMode>(UGameplayStatics::GetGameMode(World));
		CachedGameMode = GameMode;
		return GameMode;
	}

	template <typename TargetClass>
	static TargetClass* SpawnBPActor(const FString& Folder, const FString& ActorName, const FTransform& Transform)
	{
		if (!GEngine || !GEngine->GameViewport)
		{
			return nullptr;
		}

		const auto World = GEngine->GameViewport->GetWorld();
		if (!IsValid(World))
		{
			return nullptr;
		}

		const FString Path = FString::Printf(
			TEXT("/Script/Engine.Blueprint'/Game/%s/%s.%s_C'"), *Folder, *ActorName, *ActorName);

		const auto ActorClass = LoadClass<AActor>(nullptr, *Path);
		if (IsValid(ActorClass))
		{
			FActorSpawnParameters SpawnPawns;
			SpawnPawns.SpawnCollisionHandlingOverride =
				ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

			return World->SpawnActor<TargetClass>(ActorClass, Transform, SpawnPawns);
		}

		return nullptr;
	}

	UFUNCTION(BlueprintCallable, Category = "GlobalFunc")
	static ACharacterBase* GetPlayer()
	{
		return GetPlayerController()->GetCurCharacter();
	}

	static FString GetLocalizationName(const FString& InStrID)
	{
		const auto TbLocalizationData = UGlobalFunc::GetSubsystem<UDataSystem>()->GetLocalizationData(InStrID);
		if (TbLocalizationData != nullptr)
		{
			return UDataFunc::StdToFString(TbLocalizationData->cn);
		}
		return "";
	}

	template <typename T>
	static FString GetLocalNameByEnum(T EnumValue)
	{
		const FString EnumName = UDataFunc::GetEnumName(EnumValue);
		const auto TbLocalData = UGlobalFunc::GetSubsystem<UDataSystem>()->GetLocalizationData(EnumName);
		if (TbLocalData != nullptr)
		{
			return UDataFunc::StdToFString(TbLocalData->cn);
		}
		return "";
	}
};
