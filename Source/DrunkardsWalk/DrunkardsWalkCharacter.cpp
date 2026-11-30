#include "DrunkardsWalkCharacter.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "UObject/ConstructorHelpers.h"

ADrunkardsWalkCharacter::ADrunkardsWalkCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	GetCapsuleComponent()->InitCapsuleSize(34.0f, 88.0f);

	// Keep gameplay on the X/Z plane; Y is depth.
	GetCharacterMovement()->bConstrainToPlane = true;
	GetCharacterMovement()->SetPlaneConstraintNormal(FVector(0.0f, 1.0f, 0.0f));
	GetCharacterMovement()->bSnapToPlaneAtStart = true;
	GetCharacterMovement()->MaxWalkSpeed = 360.0f;
	GetCharacterMovement()->JumpZVelocity = 520.0f;
	GetCharacterMovement()->AirControl = 0.35f;

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 1400.0f;
	CameraBoom->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));
	CameraBoom->bDoCollisionTest = false;
	CameraBoom->bUsePawnControlRotation = false;

	SideCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("SideCamera"));
	SideCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	SideCamera->ProjectionMode = ECameraProjectionMode::Orthographic;
	SideCamera->OrthoWidth = 1800.0f;
	SideCamera->bUsePawnControlRotation = false;

	// Temporary blocky stand-in so the character is visible before art is ready.
	PlaceholderVisual = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlaceholderVisual"));
	PlaceholderVisual->SetupAttachment(GetCapsuleComponent());
	PlaceholderVisual->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	PlaceholderVisual->SetRelativeLocation(FVector(0.0f, 0.0f, 0.0f));
	PlaceholderVisual->SetRelativeScale3D(FVector(0.42f, 0.18f, 0.88f));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		PlaceholderVisual->SetStaticMesh(CubeMesh.Object);
	}
}

void ADrunkardsWalkCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void ADrunkardsWalkCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	check(PlayerInputComponent);
	PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &ADrunkardsWalkCharacter::MoveRight);
	PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &ADrunkardsWalkCharacter::JumpPressed);
	PlayerInputComponent->BindAction(TEXT("Jump"), IE_Released, this, &ADrunkardsWalkCharacter::JumpReleased);
}

void ADrunkardsWalkCharacter::MoveRight(float Value)
{
	if (Controller && !FMath::IsNearlyZero(Value))
	{
		AddMovementInput(FVector::ForwardVector, Value);
	}
}

void ADrunkardsWalkCharacter::JumpPressed()
{
	Jump();
}

void ADrunkardsWalkCharacter::JumpReleased()
{
	StopJumping();
}
