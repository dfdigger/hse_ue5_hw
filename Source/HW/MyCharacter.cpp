// Fill out your copyright notice in the Description page of Project Settings.

#include "MyCharacter.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Engine/Engine.h"
#include "Perception/AIPerceptionStimuliSourceComponent.h"
#include "Perception/AISense_Sight.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

AMyCharacter::AMyCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	StimuliSource = CreateDefaultSubobject<UAIPerceptionStimuliSourceComponent>(TEXT("StimuliSource"));

	TorchMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TorchMesh"));
	TorchMesh->SetMobility(EComponentMobility::Movable);
	TorchMesh->SetupAttachment(GetMesh(), TEXT("hand_r"));
	TorchMesh->SetRelativeLocation(FVector(8.f, 4.f, 0.f));
	TorchMesh->SetRelativeRotation(FRotator(0.f, 0.f, 90.f));
	TorchMesh->SetRelativeScale3D(FVector(0.08f, 0.08f, 0.35f));
	TorchMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube"));
	if (CubeMesh.Succeeded())
	{
		TorchMesh->SetStaticMesh(CubeMesh.Object);
	}

	TorchLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("TorchLight"));
	TorchLight->SetupAttachment(TorchMesh);
	TorchLight->SetRelativeLocation(FVector(0.f, 0.f, 60.f));
	TorchLight->SetIntensity(8000.f);
	TorchLight->SetAttenuationRadius(900.f);
	TorchLight->SetLightColor(FLinearColor(1.f, 0.55f, 0.2f));
	TorchLight->SetVisibility(false);
	TorchLight->bUseInverseSquaredFalloff = true;
}

void AMyCharacter::BeginPlay()
{
	Super::BeginPlay();

	bSprintKeyHeld = false;
	bSprintBlocked = false;
	ApplySprintState(false);

	if (StimuliSource)
	{
		StimuliSource->RegisterForSense(UAISense_Sight::StaticClass());
		StimuliSource->RegisterWithPerceptionSystem();
	}

	if (TorchMesh && GetMesh())
	{
		TorchMesh->SetMobility(EComponentMobility::Movable);
		TorchMesh->AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, TEXT("hand_r"));
		TorchMesh->SetRelativeLocation(FVector(8.f, 4.f, 0.f));
		TorchMesh->SetRelativeRotation(FRotator(0.f, 0.f, 90.f));
		TorchMesh->SetRelativeScale3D(FVector(0.08f, 0.08f, 0.35f));
		TorchMID = TorchMesh->CreateDynamicMaterialInstance(0);
	}

	ApplyTorchState();
}

void AMyCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	const bool bMoving = GetVelocity().SizeSquared2D() > 25.f;
	const bool bShouldSprint = bSprintKeyHeld && !bSprintBlocked && Stamina > 0.f && bMoving;
	if (bShouldSprint != bIsSprinting)
	{
		ApplySprintState(bShouldSprint);
	}

	if (bIsSprinting)
	{
		Stamina = FMath::Max(0.f, Stamina - StaminaDrainRate * DeltaTime);
		if (Stamina <= 0.f)
		{
			bSprintBlocked = true;
			ApplySprintState(false);
		}
	}
	else
	{
		Stamina = FMath::Min(MaxStamina, Stamina + StaminaRegenRate * DeltaTime);
	}

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(1, 0.2f, FColor::Green,
			FString::Printf(TEXT("Stamina: %.0f | Torch: %s"),
				Stamina,
				bIsTorchOn ? TEXT("ON") : TEXT("OFF")));
	}
}

void AMyCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!EnhancedInputComponent)
	{
		return;
	}

	if (SprintAction)
	{
		EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Started, this, &AMyCharacter::StartSprint);
		EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Completed, this, &AMyCharacter::StopSprint);
		EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Canceled, this, &AMyCharacter::StopSprint);
	}

	if (InteractAction)
	{
		EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Started, this, &AMyCharacter::Interact);
	}

	if (TorchAction)
	{
		EnhancedInputComponent->BindAction(TorchAction, ETriggerEvent::Started, this, &AMyCharacter::ToggleTorch);
	}
}

void AMyCharacter::StartSprint()
{
	bSprintKeyHeld = true;
}

void AMyCharacter::StopSprint()
{
	bSprintKeyHeld = false;
	bSprintBlocked = false;
}

void AMyCharacter::Interact()
{
	OnInteract.Broadcast();
}

void AMyCharacter::ToggleTorch()
{
	bIsTorchOn = !bIsTorchOn;
	ApplyTorchState();
}

void AMyCharacter::ApplyTorchState()
{
	if (TorchLight)
	{
		TorchLight->SetVisibility(bIsTorchOn);
	}

	if (TorchMID)
	{
		TorchMID->SetScalarParameterValue(TorchEmissiveParam, bIsTorchOn ? TorchEmissiveOn : 0.f);
	}
}

void AMyCharacter::ApplySprintState(bool bShouldSprint)
{
	bIsSprinting = bShouldSprint;

	if (UCharacterMovementComponent* Movement = GetCharacterMovement())
	{
		Movement->MaxWalkSpeed = bShouldSprint ? SprintSpeed : WalkSpeed;
	}
}
