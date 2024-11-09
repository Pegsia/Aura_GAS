// Copyright QiuXuan


#include "AbilitySystem/Ability/AuraGameplayAbility_LifeSiphon.h"

FString UAuraGameplayAbility_LifeSiphon::GetCurrentLevelDescription(const int32& AbilityLevel)
{
	const FString CurrentLevelString = FString::Printf(TEXT(
			// Title
			"<Title>Life Siphon</>\n"
			// AbilityLevel
			"<Small>Level: </><Level>%d</>\n"
			// Description
			"<Default>Passive Ability, Auto Activate.</>\n\n"
			"<Default>Restore 0.2 of the health that caused damage.</>"),
			 AbilityLevel);
	return CurrentLevelString;
}

FString UAuraGameplayAbility_LifeSiphon::GetNextLevelDescription(const int32& AbilityLevel)
{	
	const FString NextLevelString = FString::Printf(TEXT(
			// Title
			"<Title>NEXT LEVEL</>\n"
			// AbilityLevel
			"<Small>Level: </><Gray>%d -> </><Level>%d</>\n"
			// Description
			"<Default>Passive Ability, Auto Activate.</>\n\n"
			"<Default>Restore 0.2 of the health that caused damage.</>"),
			AbilityLevel - 1, AbilityLevel);
	return NextLevelString;
}
