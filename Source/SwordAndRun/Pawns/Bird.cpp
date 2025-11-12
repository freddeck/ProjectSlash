// Fill out your copyright notice in the Description page of Project Settings.

#include "SwordAndRun/Pawns/Bird.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "UObject/ObjectPtr.h"
#include "Components/InputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"




// Sets default values
ABird::ABird()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it
	PrimaryActorTick.bCanEverTick = true;

	//Initialize and set up capsule component
	Capsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));
	Capsule->SetCapsuleRadius(16.f);
	Capsule->SetCapsuleHalfHeight(22.f);
	SetRootComponent(Capsule);

	//Initialize and attach skeletal mesh component to capsule
	BirdMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("BirdMesh"));
	BirdMesh->SetupAttachment(RootComponent);

	//Initialize and set up spring arm
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Spring Arm"));
	SpringArm->TargetArmLength = 200.f;
	SpringArm->AddLocalRotation(FRotator(-10.f, 0.f, 0.f));
	SpringArm->SetupAttachment(GetRootComponent());

	//Initialize the camera component and attach to spring arm
	ViewCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("ViewCamera"));
	ViewCamera->SetupAttachment(SpringArm);

	//Auto-possess the player
	AutoPossessPlayer = EAutoReceiveInput::Player0;	
	
}

void ABird::BeginPlay()
{
	Super::BeginPlay();

	//Check if the actor has a player controller and add input mapping conxtext
	if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(BirdMappingContext, 0);
		}
	}
} 

void ABird::Move(const FInputActionValue& Value)
{	
	const float DirectionValue = Value.Get<float>();

	// Move the bird forward if there's a valid controller and non-zero input
	if(Controller && (DirectionValue != 0.f))
	{
		FVector Forward = GetActorForwardVector();
		AddMovementInput(Forward, DirectionValue);
	}
}

void ABird::Strafe(const FInputActionValue& Value)
{
	const float DirectionValue = Value.Get<float>();

	// Strafe the bird if there's a valid controller and non-zero input
	if (Controller && (DirectionValue != 0.f))
	{
		FVector Forward = GetActorRightVector();
		AddMovementInput(Forward, DirectionValue);
	}
}

void ABird::Look(const FInputActionValue& Value)
{
	const FVector2D LookAxisValue = Value.Get<FVector2D>();

	// Allow the bird to look around based on input
	if (GetController())
	{
		AddControllerYawInput(LookAxisValue.X);
		AddControllerPitchInput(LookAxisValue.Y);
	}
}


void ABird::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Bind functionality to input
void ABird::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	// Bind input actions using enhanced input component
	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ABird::Move);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ABird::Look);
		EnhancedInputComponent->BindAction(StrafeAction, ETriggerEvent::Triggered, this, &ABird::Strafe);
	}
}

