// Copyright QiuXuan


#include "Actor/AuraEffectActor.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "AuraAbilitySystemComponent.h"
#include "AuraGameplayAbility.h"
#include "AuraGameplayTags.h"
#include "Aura/Aura.h"
#include "Aura/AuraLogChannels.h"

DECLARE_CYCLE_STAT(TEXT("EffectActorTick"), STAT_EffectActorTick, STATGROUP_Aura);

AAuraEffectActor::AAuraEffectActor()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickInterval = 0.05f;
	SetRootComponent(CreateDefaultSubobject<USceneComponent>("SceneRoot"));
	
	EffectMesh = CreateDefaultSubobject<UStaticMeshComponent>("EffectMesh");
	EffectMesh->SetupAttachment(GetRootComponent());
	EffectMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	EffectMesh->SetGenerateOverlapEvents(false);

	bReplicates = true;
}

void AAuraEffectActor::BeginPlay()
{
	Super::BeginPlay();
	
	if(!bRotateMovement && !bSinusoidalMovement)
	{
		PrimaryActorTick.SetTickFunctionEnable(false);
	}
	SinePeriod = 2 * PI / SinePeriodConstant;
}

void AAuraEffectActor::NetMulticastSpawnTransform_Implementation()
{
	ENetMode N = GetNetMode();
	UE_LOG(LogAura, Log, TEXT("Spawn"))
	SpawnTransform();
}

void AAuraEffectActor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	SCOPE_CYCLE_COUNTER(STAT_EffectActorTick);
	RunningTime += DeltaSeconds;
	if(RunningTime >= SinePeriod) RunningTime = 0.f;
	if(!bPauseTickMovement) TickMovement(DeltaSeconds);	
}

void AAuraEffectActor::SpawnTransform_Implementation()
{
	bPauseTickMovement = false;
}

void AAuraEffectActor::TickMovement(float DeltaTime) const
{
	if(bRotateMovement)
	{
		EffectMesh->AddRelativeRotation(FRotator(0.f, RotationRate * DeltaTime, 0.f));
	}
	if(bSinusoidalMovement)
	{
		EffectMesh->SetRelativeLocation(FVector(0.f, 0.f, SineAmplitude * FMath::Sin(RunningTime * SinePeriodConstant)));
	}
}

void AAuraEffectActor::ApplyEffectToTarget(AActor* TargetActor, TSubclassOf<UGameplayEffect> GameplayEffectClass)
{
	if(TargetActor->ActorHasTag(ACTOR_TAG_ENEMY) && !bApplyEffectsToEnemies) return;
	
	UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor);
	if (TargetASC == nullptr) return;
	check(GameplayEffectClass);
	
	FGameplayEffectContextHandle EffectContextHandle = TargetASC->MakeEffectContext();
	EffectContextHandle.AddSourceObject(this);
	const FGameplayEffectSpecHandle EffectSpecHandle = TargetASC->MakeOutgoingSpec(GameplayEffectClass, ActorLevel, EffectContextHandle);
	const FActiveGameplayEffectHandle ActiveEffectHandle = TargetASC->ApplyGameplayEffectSpecToSelf(*EffectSpecHandle.Data.Get());

	// 只有GameplayEffect的持续时间为Infinite且需要移除时才做记录
	const bool bIsInfiniteEffect = EffectSpecHandle.Data.Get()->Def.Get()->DurationPolicy == EGameplayEffectDurationType::Infinite;
	if (bIsInfiniteEffect && InfiniteEffectRemovalPolicy == EEffectRemovalPolicy::RemoveOnEndOverlap)
	{
		ActiveEffectHandleMap.Add(ActiveEffectHandle, TargetASC);
	}

	if (bDestroyOnEffectApplication && !bIsInfiniteEffect)
	{
		Destroy();
	}
}

void AAuraEffectActor::OnBeginOverlap(AActor* TargetActor)
{
	if(bEquipAbility)
	{
		if(UAuraAbilitySystemComponent* AuraASC = Cast<UAuraAbilitySystemComponent>(UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor)))
		{			
			FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(AbilityClass.LoadSynchronous(), 1);
			if (const UAuraGameplayAbility* AuraAbility = Cast<UAuraGameplayAbility>(AbilitySpec.Ability))
			{
				AbilitySpec.DynamicAbilityTags.AddTag(AuraAbility->StartupInputTag);
				AbilitySpec.DynamicAbilityTags.AddTag(FAuraGameplayTags::Get().Abilities_Status_Equipped);
				AuraASC->GiveAbility(AbilitySpec);
				AuraASC->ClientEquipAbility(AbilityTag, FAuraGameplayTags::Get().Abilities_Status_Equipped, AuraAbility->StartupInputTag, FGameplayTag());
			}
			
			// AuraASC->ServerEquipAbility(AbilityTag, AbilityInputTag);
			
			// FStreamableManager& StreamableManager = UAssetManager::GetStreamableManager();
			// FSoftObjectPath ObjectPath = AbilityClass.ToSoftObjectPath();
			
			// TSharedPtr<FStreamableHandle> AbilityClassHandle = StreamableManager.RequestAsyncLoad(
			// 	ObjectPath,
			// 	FStreamableDelegate::CreateLambda([=]()
			// 	{
			// 		if(UObject* LoadedObj = AbilityClassHandle.Get()->GetLoadedAsset())
			// 		{
			// 			UClass* Class = Cast<UClass>(LoadedObj);
			// 			FGameplayAbilitySpec AbilitySpec = FGameplayAbilitySpec(Class, 1);
			// 			if (const UAuraGameplayAbility* AuraAbility = Cast<UAuraGameplayAbility>(AbilitySpec.Ability))
			// 			{
			// 				AbilitySpec.DynamicAbilityTags.AddTag(AuraAbility->StartupInputTag);
			// 				AbilitySpec.DynamicAbilityTags.AddTag(FAuraGameplayTags::Get().Abilities_Status_Equipped);
			// 				AuraASC->GiveAbility(AbilitySpec);
			// 			}
			// 			AuraASC->ServerEquipAbility(AbilityTag, AbilityInputTag);
			// 		}
			// 	}));
		}
		Destroy();
	}
	
	if(TargetActor->ActorHasTag(ACTOR_TAG_ENEMY) && !bApplyEffectsToEnemies) return;
		
	if (InstantEffectApplicationPolicy == EEffectApplicationPolicy::ApplyOnBeginOverlap)
	{
		ApplyEffectToTarget(TargetActor, InstantGameplayEffectClass);
	}
	if (DurationEffectApplicationPolicy == EEffectApplicationPolicy::ApplyOnBeginOverlap)
	{
		ApplyEffectToTarget(TargetActor, DurationGameplayEffectClass);
	}
	if (InfiniteEffectApplicationPolicy == EEffectApplicationPolicy::ApplyOnBeginOverlap)
	{
		ApplyEffectToTarget(TargetActor, InfiniteGameplayEffectClass);
	}
}

void AAuraEffectActor::OnEndOverlap(AActor* TargetActor)
{
	if(TargetActor->ActorHasTag(ACTOR_TAG_ENEMY) && !bApplyEffectsToEnemies) return;
	
	if (InstantEffectApplicationPolicy == EEffectApplicationPolicy::ApplyOnEndOverlap)
	{
		ApplyEffectToTarget(TargetActor, InstantGameplayEffectClass);
	}
	if (DurationEffectApplicationPolicy == EEffectApplicationPolicy::ApplyOnEndOverlap)
	{
		ApplyEffectToTarget(TargetActor, DurationGameplayEffectClass);
	}
	if (InfiniteEffectApplicationPolicy == EEffectApplicationPolicy::ApplyOnEndOverlap)
	{
		ApplyEffectToTarget(TargetActor, InfiniteGameplayEffectClass);
	}

	// Remove Infinite Effect
	if (InfiniteEffectRemovalPolicy == EEffectRemovalPolicy::RemoveOnEndOverlap)
	{
		TArray<FActiveGameplayEffectHandle> HandlesToRemove;
		UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor);
		if (!IsValid(TargetASC)) return;
		// 通过ASC寻找当前Actor的FActiveGameplayEffectHandle
		for (TTuple<FActiveGameplayEffectHandle, UAbilitySystemComponent*> HandlePair : ActiveEffectHandleMap)
		{
			if (TargetASC == HandlePair.Value)
			{
				TargetASC->RemoveActiveGameplayEffect(HandlePair.Key, 1); // remove one stack
				HandlesToRemove.Add(HandlePair.Key);
			}
		}
		for (FActiveGameplayEffectHandle& Handle : HandlesToRemove)
		{
			ActiveEffectHandleMap.FindAndRemoveChecked(Handle);
		}
	}
}
