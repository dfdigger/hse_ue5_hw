// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "HWCharacter.h"
#include "MyCharacter.generated.h"

class UInputAction;
class UAIPerceptionStimuliSourceComponent;
class UStaticMeshComponent;
class UPointLightComponent;
class UMaterialInstanceDynamic;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnInteract);

UCLASS()
class HW_API AMyCharacter : public AHWCharacter
{
	GENERATED_BODY()

public:
	AMyCharacter();

	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UFUNCTION(BlueprintPure, Category = "Torch")
	bool IsTorchOn() const { return bIsTorchOn; }

	/** True while sprint speed is applied. Read by the Animation Blueprint. */
	UPROPERTY(BlueprintReadOnly, Category = "Movement")
	bool bIsSprinting = false;

	UPROPERTY(BlueprintAssignable, Category = "Interaction")
	FOnInteract OnInteract;

	UPROPERTY(VisibleAnywhere, Category = "AI")
	UAIPerceptionStimuliSourceComponent* StimuliSource;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Torch")
	UStaticMeshComponent* TorchMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Torch")
	UPointLightComponent* TorchLight;

	UPROPERTY(BlueprintReadOnly, Category = "Torch")
	bool bIsTorchOn = false;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* SprintAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* InteractAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* TorchAction;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float WalkSpeed = 500.f;

	UPROPERTY(EditAnywhere, Category = "Movement")
	float SprintSpeed = 900.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stamina")
	float Stamina = 100.f;

	UPROPERTY(EditAnywhere, Category = "Stamina")
	float MaxStamina = 100.f;

	UPROPERTY(EditAnywhere, Category = "Stamina")
	float StaminaDrainRate = 20.f;

	UPROPERTY(EditAnywhere, Category = "Stamina")
	float StaminaRegenRate = 15.f;

	UPROPERTY(EditAnywhere, Category = "Torch")
	FName TorchEmissiveParam = TEXT("EmissiveStrength");

	UPROPERTY(EditAnywhere, Category = "Torch")
	float TorchEmissiveOn = 30.f;

	void StartSprint();
	void StopSprint();
	void Interact();
	void ToggleTorch();
	void ApplyTorchState();
	void ApplySprintState(bool bShouldSprint);

	bool bSprintKeyHeld = false;
	bool bSprintBlocked = false;

	UPROPERTY()
	UMaterialInstanceDynamic* TorchMID;
};
