// Copyright QiuXuan

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Ability/AuraGameplayAbility_Passive.h"
#include "AuraGameplayAbility_LifeSiphon.generated.h"

/**
 * 
 */
UCLASS()
class AURA_API UAuraGameplayAbility_LifeSiphon : public UAuraGameplayAbility_Passive
{
	GENERATED_BODY()

protected:	
	//~ Begin AuraGameplayAbility Interface
	virtual FString GetCurrentLevelDescription(const int32& AbilityLevel) override;
	virtual FString GetNextLevelDescription(const int32& AbilityLevel) override;
	//~ End AuraGameplayAbility Interface
};
