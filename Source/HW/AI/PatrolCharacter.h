#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PatrolCharacter.generated.h"

class UMaterialInstanceDynamic;

UCLASS(Blueprintable)
class HW_API APatrolCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	APatrolCharacter();

	void SetGhostScared(bool bScared);

	UPROPERTY(EditAnywhere, Category = "AI|Movement")
	float PatrolSpeed = 250.f;

	UPROPERTY(EditAnywhere, Category = "AI|Movement")
	float ChaseSpeed = 500.f;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category = "Ghost")
	FName OpacityParam = TEXT("Opacity");

	UPROPERTY(EditAnywhere, Category = "Ghost")
	FName EmissiveColorParam = TEXT("EmissiveColor");

	UPROPERTY()
	TArray<TObjectPtr<UMaterialInstanceDynamic>> GhostMIDs;
};
