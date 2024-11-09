// Copyright QiuXuan


#include "AbilitySystem/Ability/AuraGameplayAbility_FireTornado.h"

FString UAuraGameplayAbility_FireTornado::GetCurrentLevelDescription(const int32& AbilityLevel)
{
	const float ManaCost = FMath::Abs(GetManaCost(AbilityLevel));
	const float Cooldown = FMath::Abs(GetCooldown(AbilityLevel));
	const int32 Damage = DamageAmount.GetValueAtLevel(AbilityLevel);
	
	const FString CurrentLevelString = FString::Printf(TEXT(
			// Title
			"<Title>Fire Tornado</>\n"
			// AbilityLevel
			"<Small>Level: </><Level>%d</>\n"
			// ManaCost
			"<Small>ManaCost: </><ManaCost>%.1f</>\n"
			// Cooldown
			"<Small>Cooldown: </><Cooldown>%.1f</>\n\n"
			// Description
			"<Default>Launches a Fire Tornado, causing </>"
			//Damage
			"<Damage>%d </><Default>fire damage along the path of a tornado.</>"),
			 AbilityLevel,
			 ManaCost,
			 Cooldown,
			 Damage);
	return CurrentLevelString;
}

FString UAuraGameplayAbility_FireTornado::GetNextLevelDescription(const int32& AbilityLevel)
{
	const float PreManaCost = FMath::Abs(GetManaCost(AbilityLevel - 1));
	const float ManaCost = FMath::Abs(GetManaCost(AbilityLevel));
	const float PreCooldown = FMath::Abs(GetCooldown(AbilityLevel - 1));
	const float Cooldown = FMath::Abs(GetCooldown(AbilityLevel));
	const int32 PreDamage = DamageAmount.GetValueAtLevel(AbilityLevel - 1);
	const int32 Damage = DamageAmount.GetValueAtLevel(AbilityLevel);
	
	const FString NextLevelString = FString::Printf(TEXT(
			// Title
			"<Title>NEXT LEVEL</>\n"
			// AbilityLevel
			"<Small>Level: </><Gray>%d -> </><Level>%d</>\n"
			// ManaCost
			"<Small>ManaCost: </><Gray>%.1f -> </><ManaCost>%.1f</>\n"
			// Cooldown
			"<Small>Cooldown: </><Gray>%.1f -> </><Cooldown>%.1f</>\n\n"
			// Description
			"<Default>Launches a Fire Tornado, causing </>"
			//Damage
			"<Gray>%d -> </><Damage>%d </><Default>fire damage along the path of a tornado.</>"),
			AbilityLevel - 1, AbilityLevel,
			PreManaCost, ManaCost,
			PreCooldown, Cooldown,
			PreDamage, Damage);
	return NextLevelString;
}
