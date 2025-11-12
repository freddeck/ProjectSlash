// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/SwordAndRunAnimInstance.h"
#include "Characters/SwordAndRunCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"

void USwordAndRunAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	SwordAndRunCharacter = Cast<ASwordAndRunCharacter>(TryGetPawnOwner());
	if (SwordAndRunCharacter)
	{
		SwordAndRunCharacterMovement = SwordAndRunCharacter->GetCharacterMovement();
	}
}

void USwordAndRunAnimInstance::NativeUpdateAnimation(float DeltaTime)
{
	Super::NativeUpdateAnimation(DeltaTime);

	if (SwordAndRunCharacterMovement)
	{
		GroundSpeed = UKismetMathLibrary::VSizeXY(SwordAndRunCharacterMovement->Velocity);
		IsFalling = SwordAndRunCharacterMovement->IsFalling();
		CharacterState = SwordAndRunCharacter->GetCharacterState();
		ActionState = SwordAndRunCharacter->GetActionState();
		DeathPose = SwordAndRunCharacter->GetDeathPose();
	}
}
