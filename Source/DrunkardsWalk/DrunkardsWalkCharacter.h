#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "DrunkardsWalkCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UStaticMeshComponent;

UCLASS()
class DRUNKARDSWALK_API ADrunkardsWalkCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ADrunkardsWalkCharacter();

protected:
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
	void MoveRight(float Value);
	void JumpPressed();
	void JumpReleased();

	UPROPERTY(VisibleAnywhere, Category = "Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, Category = "Camera")
	TObjectPtr<UCameraComponent> SideCamera;

	UPROPERTY(VisibleAnywhere, Category = "Visual")
	TObjectPtr<UStaticMeshComponent> PlaceholderVisual;
};
