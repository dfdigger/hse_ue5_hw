#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Perception/AIPerceptionTypes.h"
#include "PatrolAIController.generated.h"

class UBehaviorTree;
class UAIPerceptionComponent;
class UAISenseConfig_Sight;

UCLASS()
class HW_API APatrolAIController : public AAIController
{
	GENERATED_BODY()

public:
	APatrolAIController();

protected:
	virtual void BeginPlay() override;
	virtual void OnPossess(APawn* InPawn) override;

	UPROPERTY(EditAnywhere, Category = "AI")
	UBehaviorTree* BehaviorTree;

	UPROPERTY(VisibleAnywhere, Category = "AI")
	UAIPerceptionComponent* AIPerception;

	UPROPERTY(EditAnywhere, Category = "AI|Blackboard")
	FName TargetActorKey = TEXT("TargetActor");

	UPROPERTY(EditAnywhere, Category = "AI|Blackboard")
	FName PatrolLocationKey = TEXT("PatrolLocation");

	UPROPERTY(EditAnywhere, Category = "AI|Blackboard")
	FName HomeLocationKey = TEXT("HomeLocation");

	UPROPERTY(EditAnywhere, Category = "AI|Patrol")
	float PatrolRadius = 1200.f;

	UPROPERTY(EditAnywhere, Category = "AI|Patrol")
	float PatrolPointInterval = 4.f;

	UFUNCTION()
	void OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);

	void ChoosePatrolLocation();
	void ApplyChaseSpeed(bool bChase);

	FVector HomeLocation = FVector::ZeroVector;
	FTimerHandle PatrolTimer;

	UPROPERTY()
	UAISenseConfig_Sight* SightConfig;
};
