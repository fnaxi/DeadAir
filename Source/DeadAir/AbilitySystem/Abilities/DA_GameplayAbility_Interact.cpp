// CopyRight © Dead Air Game. All Rights Reserved.


#include "DA_GameplayAbility_Interact.h"

#include "Interaction/DA_InteractableInterface.h"
#include "Player/DA_PlayerController.h"

UDA_GameplayAbility_Interact::UDA_GameplayAbility_Interact()
{
	ActivationPolicy = EDA_AbilityActivationPolicy::OnInputTriggered;
}

void UDA_GameplayAbility_Interact::InputReleased(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo)
{
	Super::InputReleased(Handle, ActorInfo, ActivationInfo);

	EndAbility(Handle, ActorInfo, ActivationInfo, false, false);
}

void UDA_GameplayAbility_Interact::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
                                                   const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	const UWorld* World = GetWorld();
	if (!World)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, false, true);
		return;
	}
	
	if (ADA_PlayerController* PlayerController = GetDeadAirPlayerControllerFromActorInfo())
	{
		FVector StartLocation;
		FRotator LookRotation;
		PlayerController->GetPlayerViewPoint(StartLocation, LookRotation);

		const FVector EndLocation = StartLocation + (LookRotation.Vector() * TraceDistance);

		FHitResult HitResult;
		FCollisionQueryParams QueryParams;
		QueryParams.AddIgnoredActor(PlayerController->GetPawn());
		
		const bool bHit = World->LineTraceSingleByChannel(HitResult, StartLocation, EndLocation, TraceChannel, QueryParams);
		DrawDebugLine(World, StartLocation - 25.0f, EndLocation, FColor::Cyan, false, 3.f, 0, 1.f);

		if (bHit)
		{
			if (AActor* HitActor = HitResult.GetActor())
			{
				if (HitActor->Implements<UDA_InteractableInterface>())
				{
					Cast<IDA_InteractableInterface>(HitActor)->OnInteracted(GetDeadAirCharacterFromActorInfo());
				}
			}
		}
	}
}

void UDA_GameplayAbility_Interact::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}
