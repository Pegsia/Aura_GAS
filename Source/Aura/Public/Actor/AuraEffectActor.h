// Copyright QiuXuan

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayEffectTypes.h"
#include "AuraEffectActor.generated.h"

class UAuraGameplayAbility;
class UGameplayEffect;
class UAbilitySystemComponent;
class UTimelineComponent;

UENUM(BlueprintType)
enum class EEffectApplicationPolicy : uint8
{
	ApplyOnBeginOverlap,
	ApplyOnEndOverlap,
	DoNotApply
};

UENUM(BlueprintType)
enum class EEffectRemovalPolicy : uint8
{
	RemoveOnEndOverlap,
	DoNotRemove
};

UCLASS()
class AURA_API AAuraEffectActor : public AActor
{
	GENERATED_BODY()
	
public:	
	AAuraEffectActor();
	
	bool bPauseTickMovement = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apllied Effect")
	float ActorLevel = 1.f;

	UFUNCTION(NetMulticast, Unreliable)
	void NetMulticastSpawnTransform();
	
	UFUNCTION(BlueprintNativeEvent)
	void SpawnTransform();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ability")
	bool bEquipAbility = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(EditCondition = "bEquipAbility"), Category = "Ability")
	TSoftClassPtr<UAuraGameplayAbility> AbilityClass;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(EditCondition = "bEquipAbility"), Category = "Ability")
	FGameplayTag AbilityTag;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(EditCondition = "bEquipAbility"), Category = "Ability")
	FGameplayTag AbilityInputTag;
	
	virtual void Tick(float DeltaSeconds) override;
	
protected:
	virtual void BeginPlay() override;

	/** Tick Movement */
	UPROPERTY(EditDefaultsOnly, Category = "TickMovement")
	bool bRotateMovement = false;

	UPROPERTY(EditDefaultsOnly, Category = "TickMovement")
	float RotationRate = 45.f;
	
	UPROPERTY(EditDefaultsOnly, Category = "TickMovement")
	bool bSinusoidalMovement = false;
	
	UPROPERTY(EditDefaultsOnly, Category = "TickMovement")
	float SineAmplitude = 1.f;
	
	UPROPERTY(EditDefaultsOnly, Category = "TickMovement")
	float SinePeriodConstant = 1.f;

	float SinePeriod = 2 * PI;

	void TickMovement(float DeltaTime) const;
	
	/** Effect Apply */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Apllied Effect")
	bool bDestroyOnEffectApplication = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Apllied Effect")
	bool bApplyEffectsToEnemies = false;

	UFUNCTION(BlueprintCallable)
	void OnBeginOverlap(AActor* TargetActor);

	UFUNCTION(BlueprintCallable)
	void OnEndOverlap(AActor* TargetActor);

	UFUNCTION(BlueprintCallable)
	void ApplyEffectToTarget(AActor* TargetActor, TSubclassOf<UGameplayEffect> GameplayEffectClass);

	// Instant Effect
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Apllied Effect")
	TSubclassOf<UGameplayEffect> InstantGameplayEffectClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Apllied Effect")
	EEffectApplicationPolicy InstantEffectApplicationPolicy = EEffectApplicationPolicy::DoNotApply;

	// Duration Effect
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Apllied Effect")
	TSubclassOf<UGameplayEffect> DurationGameplayEffectClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Apllied Effect")
	EEffectApplicationPolicy DurationEffectApplicationPolicy = EEffectApplicationPolicy::DoNotApply;

	// Infinite Effect
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Apllied Effect")
	TSubclassOf<UGameplayEffect> InfiniteGameplayEffectClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Apllied Effect")
	EEffectApplicationPolicy InfiniteEffectApplicationPolicy = EEffectApplicationPolicy::DoNotApply;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Apllied Effect")
	EEffectRemovalPolicy InfiniteEffectRemovalPolicy = EEffectRemovalPolicy::DoNotRemove;

	TMap<FActiveGameplayEffectHandle, UAbilitySystemComponent*> ActiveEffectHandleMap;

private:
	float RunningTime = 0.f;
	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UStaticMeshComponent> EffectMesh;
};
