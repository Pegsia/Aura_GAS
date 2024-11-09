// Copyright QiuXuan

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Ability/AuraGameplayAbility_Damage.h"
#include "AuraGameplayAbility_ArcaneDrain.generated.h"

/**
 * 
 */
UCLASS()
class AURA_API UAuraGameplayAbility_ArcaneDrain : public UAuraGameplayAbility_Damage
{
	GENERATED_BODY()
	
protected:	
	//~ Begin AuraGameplayAbility Interface
	virtual FString GetCurrentLevelDescription(const int32& AbilityLevel) override;
	virtual FString GetNextLevelDescription(const int32& AbilityLevel) override;
	//~ End AuraGameplayAbility Interface
};
