#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PatrolCharacter.generated.h"

UCLASS()
class HW_API APatrolCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	APatrolCharacter();

	UPROPERTY(EditAnywhere, Category = "AI|Movement")
	float PatrolSpeed = 250.f;

	UPROPERTY(EditAnywhere, Category = "AI|Movement")
	float ChaseSpeed = 500.f;
};
