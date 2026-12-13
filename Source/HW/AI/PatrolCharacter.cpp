#include "PatrolCharacter.h"
#include "PatrolAIController.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Materials/MaterialInstanceDynamic.h"

APatrolCharacter::APatrolCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 500.f, 0.f);
	GetCharacterMovement()->MaxWalkSpeed = PatrolSpeed;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;

	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	AIControllerClass = APatrolAIController::StaticClass();
}

void APatrolCharacter::BeginPlay()
{
	Super::BeginPlay();

	GhostMIDs.Reset();
	if (USkeletalMeshComponent* CharacterMesh = GetMesh())
	{
		const int32 NumMaterials = CharacterMesh->GetNumMaterials();
		for (int32 Index = 0; Index < NumMaterials; ++Index)
		{
			if (UMaterialInstanceDynamic* MID = CharacterMesh->CreateDynamicMaterialInstance(Index))
			{
				GhostMIDs.Add(MID);
			}
		}
	}

	SetGhostScared(false);
}

void APatrolCharacter::SetGhostScared(bool bScared)
{
	const float Opacity = bScared ? 0.25f : 0.55f;
	const FLinearColor Emissive = bScared
		? FLinearColor(1.f, 0.15f, 0.05f)
		: FLinearColor(0.3f, 0.85f, 1.f);

	for (UMaterialInstanceDynamic* GhostMID : GhostMIDs)
	{
		if (!GhostMID)
		{
			continue;
		}

		GhostMID->SetScalarParameterValue(OpacityParam, Opacity);
		GhostMID->SetVectorParameterValue(EmissiveColorParam, Emissive);
	}
}
