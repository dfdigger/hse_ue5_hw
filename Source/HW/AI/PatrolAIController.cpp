#include "PatrolAIController.h"
#include "PatrolCharacter.h"
#include "MyCharacter.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "NavigationSystem.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"

APatrolAIController::APatrolAIController()
{
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
	SightConfig->SightRadius = 1500.f;
	SightConfig->LoseSightRadius = 2200.f;
	SightConfig->PeripheralVisionAngleDegrees = 70.f;
	SightConfig->SetMaxAge(4.f);
	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
	SightConfig->DetectionByAffiliation.bDetectFriendlies = true;

	AIPerception = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("AIPerception"));
	AIPerception->ConfigureSense(*SightConfig);
	AIPerception->SetDominantSense(SightConfig->GetSenseImplementation());
	SetPerceptionComponent(*AIPerception);
}

void APatrolAIController::BeginPlay()
{
	Super::BeginPlay();

	if (AIPerception)
	{
		AIPerception->OnTargetPerceptionUpdated.AddDynamic(this, &APatrolAIController::OnTargetPerceptionUpdated);
	}
}

void APatrolAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if (!InPawn)
	{
		return;
	}

	HomeLocation = InPawn->GetActorLocation();
	ApplyChaseSpeed(false);

	if (BehaviorTree)
	{
		RunBehaviorTree(BehaviorTree);
	}

	if (UBlackboardComponent* BlackboardComp = GetBlackboardComponent())
	{
		BlackboardComp->SetValueAsVector(HomeLocationKey, HomeLocation);
	}

	ChoosePatrolLocation();
	GetWorldTimerManager().SetTimer(PatrolTimer, this, &APatrolAIController::ChoosePatrolLocation, PatrolPointInterval, true);
	GetWorldTimerManager().SetTimer(FearTimer, this, &APatrolAIController::UpdateTorchFear, 0.2f, true);
}

void APatrolAIController::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	if (!Cast<AMyCharacter>(Actor))
	{
		return;
	}

	UBlackboardComponent* BlackboardComp = GetBlackboardComponent();
	if (!BlackboardComp)
	{
		return;
	}

	if (Stimulus.WasSuccessfullySensed())
	{
		BlackboardComp->SetValueAsObject(TargetActorKey, Actor);
		ApplyChaseSpeed(true);
	}
	else
	{
		BlackboardComp->ClearValue(TargetActorKey);
		ApplyChaseSpeed(false);
		ChoosePatrolLocation();
	}
}

void APatrolAIController::ChoosePatrolLocation()
{
	UBlackboardComponent* BlackboardComp = GetBlackboardComponent();
	if (!BlackboardComp || BlackboardComp->GetValueAsObject(TargetActorKey))
	{
		return;
	}

	UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
	if (!NavSys)
	{
		return;
	}

	FNavLocation NavLocation;
	if (NavSys->GetRandomReachablePointInRadius(HomeLocation, PatrolRadius, NavLocation))
	{
		BlackboardComp->SetValueAsVector(PatrolLocationKey, NavLocation.Location);
	}
}

void APatrolAIController::UpdateTorchFear()
{
	UBlackboardComponent* BlackboardComp = GetBlackboardComponent();
	APawn* ControlledPawn = GetPawn();
	if (!BlackboardComp || !ControlledPawn)
	{
		return;
	}

	AMyCharacter* Player = Cast<AMyCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	bool bAfraid = false;

	if (Player && Player->IsTorchOn())
	{
		const float Distance = FVector::Dist(ControlledPawn->GetActorLocation(), Player->GetActorLocation());
		bAfraid = Distance <= FearRadius;
	}

	BlackboardComp->SetValueAsBool(AfraidKey, bAfraid);

	if (APatrolCharacter* Ghost = Cast<APatrolCharacter>(ControlledPawn))
	{
		Ghost->SetGhostScared(bAfraid);
	}

	if (!bAfraid)
	{
		return;
	}

	ApplyChaseSpeed(false);

	const FVector Away = (ControlledPawn->GetActorLocation() - Player->GetActorLocation()).GetSafeNormal();
	FVector Candidate = ControlledPawn->GetActorLocation() + Away * 800.f;

	if (UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld()))
	{
		FNavLocation NavLocation;
		if (NavSys->GetRandomReachablePointInRadius(Candidate, 400.f, NavLocation))
		{
			Candidate = NavLocation.Location;
		}
	}

	BlackboardComp->SetValueAsVector(FleeLocationKey, Candidate);
}

void APatrolAIController::ApplyChaseSpeed(bool bChase)
{
	APatrolCharacter* PatrolPawn = Cast<APatrolCharacter>(GetPawn());
	if (!PatrolPawn)
	{
		return;
	}

	if (UCharacterMovementComponent* Movement = PatrolPawn->GetCharacterMovement())
	{
		Movement->MaxWalkSpeed = bChase ? PatrolPawn->ChaseSpeed : PatrolPawn->PatrolSpeed;
	}
}
