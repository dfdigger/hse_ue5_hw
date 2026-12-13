// Fill out your copyright notice in the Description page of Project Settings.

#include "MyCharacter.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Engine/Engine.h"
#include "Perception/AIPerceptionStimuliSourceComponent.h"
#include "Perception/AISense_Sight.h"

AMyCharacter::AMyCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	StimuliSource = CreateDefaultSubobject<UAIPerceptionStimuliSourceComponent>(TEXT("StimuliSource"));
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
			FString::Printf(TEXT("Stamina: %.0f"), Stamina));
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

void AMyCharacter::ApplySprintState(bool bShouldSprint)
{
	bIsSprinting = bShouldSprint;

	if (UCharacterMovementComponent* Movement = GetCharacterMovement())
	{
		Movement->MaxWalkSpeed = bShouldSprint ? SprintSpeed : WalkSpeed;
	}
}
