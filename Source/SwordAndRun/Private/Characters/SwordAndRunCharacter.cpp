// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/SwordAndRunCharacter.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "HUD/LockOnIndicatorComponent.h"
#include "HUD/SwordAndRunHUD.h"
#include "HUD/SwordAndRunOverlay.h"
#include "Components/AttributeComponent.h"
#include "Items/Soul.h"
#include "Items/Treasure.h"
#include "Items/Potion.h"
/*Includes for Enhanced Input System*/
#include "Components/InputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"

/*Includes for Camera Boom and Camera*/
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GroomComponent.h"
#include "Items/Item.h"
#include "Items/Weapon/Weapon.h"

/*Includes for Animations*/
#include "Animation/AnimInstance.h"

#include "Math/UnrealMathUtility.h"

/*For reset on death*/
#include "Kismet/GameplayStatics.h"

ASwordAndRunCharacter::ASwordAndRunCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 400.f, 0.f);

	GetMesh()->SetCollisionObjectType(ECollisionChannel::ECC_WorldDynamic);
	GetMesh()->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	GetMesh()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Visibility, ECollisionResponse::ECR_Block);
	GetMesh()->SetCollisionResponseToChannel(ECollisionChannel::ECC_WorldDynamic, ECollisionResponse::ECR_Overlap);
	GetMesh()->SetGenerateOverlapEvents(true);

	//Initialize and set up camera boom
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->TargetArmLength = 200.f;
	CameraBoom->AddLocalRotation(FRotator(-10.f, 0.f, 0.f));
	CameraBoom->SetupAttachment(GetRootComponent());

	//Initialize and set up camera
	ViewCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	ViewCamera->SetupAttachment(CameraBoom);

	//Initialize and set up hair
	Hair = CreateDefaultSubobject<UGroomComponent>(TEXT("Hair"));
	Hair->SetupAttachment(GetMesh());
	Hair->AttachmentName = FString("head");

	//Initialize and set up eyebrows
	Eyebrows = CreateDefaultSubobject<UGroomComponent>(TEXT("Eyebrows"));
	Eyebrows->SetupAttachment(GetMesh());
	Eyebrows->AttachmentName = FString("head");

	LockOnSphere = CreateDefaultSubobject<USphereComponent>(TEXT("LockOnSphere"));
	LockOnSphere->SetupAttachment(GetRootComponent());
	LockOnSphere->SetRelativeLocation(FVector(0.f, 0.f, 100.f));
	LockOnSphere->SetSphereRadius(1000.f);
	LockOnSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	LockOnSphere->SetCollisionObjectType(ECollisionChannel::ECC_Pawn);
	LockOnSphere->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	LockOnSphere->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Overlap);
	LockOnSphere->SetGenerateOverlapEvents(true);
}

void ASwordAndRunCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	// Bind input actions using enhanced input component
	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(MovementAction, ETriggerEvent::Triggered, this, &ASwordAndRunCharacter::Move);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ASwordAndRunCharacter::Look);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Triggered, this, &ASwordAndRunCharacter::Jump);
		EnhancedInputComponent->BindAction(EquipAction, ETriggerEvent::Triggered, this, &ASwordAndRunCharacter::EKeyPressed);
		EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Triggered, this, &ASwordAndRunCharacter::Attack);
		EnhancedInputComponent->BindAction(LockOnAction, ETriggerEvent::Triggered, this, &ASwordAndRunCharacter::LockOn);
		EnhancedInputComponent->BindAction(DodgeAction, ETriggerEvent::Triggered, this, &ASwordAndRunCharacter::Dodge);
	}
}

void ASwordAndRunCharacter::Jump()
{
	if (IsUnoccupied())
	{
		Super::Jump();
	}
}

void ASwordAndRunCharacter::GetHit_Implementation(const FVector& ImpactPoint, AActor* Hitter)
{
	Super::GetHit_Implementation(ImpactPoint, Hitter);
	SetWeaponCollisionEnabled(ECollisionEnabled::NoCollision);
	if (Attributes && Attributes->GetHealthPercent() > 0.f)
	{
		ActionState = EActionState::EAS_HitReaction;
	}
	
}

float ASwordAndRunCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	HandleDamage(DamageAmount);
	SetHUDHealth();
	return DamageAmount;
}

void ASwordAndRunCharacter::SetOverLappingItem(AItem* Item)
{
	OverlappingItem = Item;
}

void ASwordAndRunCharacter::AddSouls(ASoul* Soul) 
{
	if (Attributes && SwordAndRunOverlay)
	{
		Attributes->AddSouls(Soul->GetSouls());
		SwordAndRunOverlay->SetSouls(Attributes->GetSouls());
	}
	UE_LOG(LogTemp, Warning, TEXT("ASwordAndRunCharacter::AddSouls"))
}

void ASwordAndRunCharacter::AddGold(ATreasure* Treasure)
{
	if (Attributes && SwordAndRunOverlay)
	{
		Attributes->AddGold(Treasure->GetGold());
		SwordAndRunOverlay->SetGold(Attributes->GetGold());
	}
}

void ASwordAndRunCharacter::AddHealth(APotion* Potion)
{
	if (Attributes && SwordAndRunOverlay)
	{
		Attributes->AddHealth(Potion->GetAmountOfHealth());
		SwordAndRunOverlay->SetHealthBarPercent(Attributes->GetHealthPercent());
		if (SwordAndRunOverlay->BlinkHealthBar)
		{
			SwordAndRunOverlay->PlayAnimation(SwordAndRunOverlay->BlinkHealthBar);
		}
	}
}
void ASwordAndRunCharacter::BeginPlay()
{
	Super::BeginPlay();

	//Check if the actor has a player controller and add input mapping conxtext
	if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(SwordAndRunContext, 0);
		}
	}

	if (LockOnSphere)
	{
		LockOnSphere->OnComponentBeginOverlap.AddDynamic(this, &ASwordAndRunCharacter::OnLockOnSphereBeginOverlap);
		UE_LOG(LogTemp, Warning, TEXT("Bound overlap event to LockOnSphere"));
	}

	LockOnSphere->OnComponentEndOverlap.AddDynamic(this, &ASwordAndRunCharacter::OnLockOnSphereEndOverlap);

	Tags.Add(FName("EngageableTarget"));
	Tags.Add(FName("PlayerCharacter"));
	
	InitializeSwordAndRunOverlay();
}

void ASwordAndRunCharacter::Tick(float DeltaTime)
{
	if (bIsLockedOn)
	{
		UpdateLockOnCameraRotation(DeltaTime);
	}

	if (Attributes && SwordAndRunOverlay)
	{
		Attributes->RegenStamina(DeltaTime);
		SwordAndRunOverlay->SetStaminaBarPercent(Attributes->GetStaminaPercent());
	}

	HandleLungeMovement(DeltaTime);
}

void ASwordAndRunCharacter::HandleLungeMovement(float DeltaTime)
{
	if (bIsLunging)
	{
		FVector CurrentLocation = GetActorLocation();
		FVector NewLocation = FMath::VInterpConstantTo(CurrentLocation, LungeTargetLocation, DeltaTime, AttackLungeSpeed);
		SetActorLocation(NewLocation);

		if (FVector::DistSquared(NewLocation, LungeTargetLocation) < 10.f)
		{
			bIsLunging = false;
		}
	}
}

void ASwordAndRunCharacter::BeginLunge()
{
	if (CurrentLockOnTarget)
	{
		const float MinLungeDistance = 150.f;
		const float DistanceToTarget = FVector::Dist(GetActorLocation(), CurrentLockOnTarget->GetActorLocation());

		if (DistanceToTarget > MinLungeDistance) {
			const FVector Forward = GetActorForwardVector();
			LungeTargetLocation = GetActorLocation() + Forward * AttackLungeDistance;
			bIsLunging = true;
		}

	}
}

void ASwordAndRunCharacter::Move(const FInputActionValue& Value)
{
	if (ActionState != EActionState::EAS_Unoccupied) return;
	const FVector2D MovementVector = Value.Get<FVector2D>();
	
	if (bIsLockedOn && CurrentLockOnTarget)
	{
		const FVector Forward = GetActorForwardVector();
		const FVector Right = GetActorRightVector();

		AddMovementInput(Forward, MovementVector.Y);
		AddMovementInput(Right, MovementVector.X);
	}
	else
	{
		//Moves the character the direction the controller is facing
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0.f, Rotation.Yaw, 0.f);

		const FVector ForwadDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		AddMovementInput(ForwadDirection, MovementVector.Y);
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		AddMovementInput(RightDirection, MovementVector.X);
	}

}

void ASwordAndRunCharacter::Look(const FInputActionValue& Value)
{
	const FVector2D LookAxisValue = Value.Get<FVector2D>();

	// Allow the character to look around
	if (GetController())
	{
		AddControllerYawInput(LookAxisValue.X);
		AddControllerPitchInput(LookAxisValue.Y);
	}
}

void ASwordAndRunCharacter::EKeyPressed()
{
	TObjectPtr<AWeapon> OverlappingWeapon = Cast<AWeapon>(OverlappingItem);
	if (OverlappingWeapon)
	{
		if (EquippedWeapon)
		{
			EquippedWeapon->Destroy();
		}
		EquipWeapon(OverlappingWeapon);
	}
	else
	{
		if (CanDisarm())
		{
			Disarm();
		}
		else if (CanArm())
		{
			Arm();
		}
	}
}

void ASwordAndRunCharacter::Attack()
{
	Super::Attack();
	if (CanAttack())
	{
		WeaponTypeMontage();
		ActionState = EActionState::EAS_Attacking;
		// Lunge logic
		BeginLunge();
	}

}

void ASwordAndRunCharacter::Dodge()
{
	if (IsOccupied() || !HasEnoughStamina()) return;
	PlayDodgeMontage();
	if (Attributes && SwordAndRunOverlay)
	{
		Attributes->UseStamina(Attributes->GetDodgeCost());
		SwordAndRunOverlay->SetStaminaBarPercent(Attributes->GetStaminaPercent());
	}
	ActionState = EActionState::EAS_Dodge;
}

void ASwordAndRunCharacter::LockOn()
{
	UE_LOG(LogTemp, Warning, TEXT("LockOn Button Pressed"))
	SelectLockOnTarget();
}

void ASwordAndRunCharacter::SelectLockOnTarget()
{
	// Locks onto nothing, if nothing is within range
	if (LockOnTargets.Num() == 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("No target in range"))
		return;
	}

	// If we aren't currently locked onto anything, just grab the first one
	if (!CurrentLockOnTarget)
	{
		CurrentLockOnTarget = LockOnTargets[0];
		UE_LOG(LogTemp, Warning, TEXT("Locked on to: %s"), *CurrentLockOnTarget->GetName());
		bIsLockedOn = true;
		UE_LOG(LogTemp, Warning, TEXT("bIsLockedOn: %s"), bIsLockedOn ? TEXT("true") : TEXT("false"));
		ShowLockOnIndicator();
		return;
	
	}

	// Checks which target is already locked onto
	int32 CurrentIndex = LockOnTargets.IndexOfByKey(CurrentLockOnTarget);

	// If current target isn't in the array anymore, pick the first available one
	if (CurrentIndex == INDEX_NONE)
	{
		CurrentLockOnTarget = LockOnTargets[0];
		UE_LOG(LogTemp, Warning, TEXT("Current target was not in array. Locking onto first."));
		return;
	}

	HideLockOnIndicator();
	// Move to next target using a modulo operator
	int32 NextIndex = (CurrentIndex + 1) % LockOnTargets.Num();
	CurrentLockOnTarget = LockOnTargets[NextIndex];
	ShowLockOnIndicator();

	UE_LOG(LogTemp, Warning, TEXT("Switched lock-on to: %s"), *CurrentLockOnTarget->GetName());
}

void ASwordAndRunCharacter::HideLockOnIndicator()
{
	if (CurrentLockOnTarget)
	{
		if (ULockOnIndicatorComponent* LockOnComponent = CurrentLockOnTarget->FindComponentByClass<ULockOnIndicatorComponent>())
		{
			LockOnComponent->SetVisibility(false);
		}
	}
}

void ASwordAndRunCharacter::ShowLockOnIndicator()
{
	if (CurrentLockOnTarget)
	{
		if (ULockOnIndicatorComponent* LockOnComponent = CurrentLockOnTarget->FindComponentByClass<ULockOnIndicatorComponent>())
		{
			LockOnComponent->SetVisibility(true);
		}
	}
}

void ASwordAndRunCharacter::ClearLockOnTarget()
{
	CurrentLockOnTarget = nullptr;
	bIsLockedOn = false;
	UE_LOG(LogTemp, Warning, TEXT("Cleared lock-on target."));
	EnableCharacterRotation();
}

void ASwordAndRunCharacter::EnableCharacterRotation()
{
	CameraBoom->bUsePawnControlRotation = true;
	bUseControllerRotationYaw = false;
	GetCharacterMovement()->bOrientRotationToMovement = true;
}

void ASwordAndRunCharacter::UpdateLockOnCameraRotation(float DeltaTime)
{
	if (!bIsLockedOn || !CurrentLockOnTarget) return;

	DisableCharacterRotation();

	FVector DirectionToTarget = CurrentLockOnTarget->GetActorLocation() - GetActorLocation();
	DirectionToTarget.Z = 0.f;
	
	FRotator TargetRotation = DirectionToTarget.Rotation();
	const FRotator NewRotation = FMath::RInterpTo(
		GetActorRotation(),
		TargetRotation,
		DeltaTime,
		5.f
	);
	SetActorRotation(NewRotation);

}

void ASwordAndRunCharacter::DisableCharacterRotation()
{
	CameraBoom->bUsePawnControlRotation = false;
	bUseControllerRotationYaw = false;
	GetCharacterMovement()->bOrientRotationToMovement = false;
}

void ASwordAndRunCharacter::EquipWeapon(TObjectPtr<AWeapon> Weapon)
{
	OverlappingItem = nullptr;
	EquippedWeapon = Weapon;

	if (EquippedWeapon && EquippedWeapon->GetWeaponType() == EWeaponType::EWT_OneHandedWeapon)
	{
		Weapon->Equip(GetMesh(), FName("RightHandSocket"), this, this);
		CharacterState = ECharacterState::ECS_EquippedOneHandedWeapon;

		//UE_LOG(LogTemp, Log, TEXT("Equipped a one-handed weapon."));
	}
	else if (EquippedWeapon && EquippedWeapon->GetWeaponType() == EWeaponType::EWT_TwoHandedWeapon)
	{
		Weapon->Equip(GetMesh(), FName("TwoHandedSocket"), this, this);
		CharacterState = ECharacterState::ECS_EquippedTwoHandedWeapon;

		//UE_LOG(LogTemp, Log, TEXT("Equipped a two-handed weapon."));
	}
}

void ASwordAndRunCharacter::AttackEnd()
{
	ActionState = EActionState::EAS_Unoccupied;
	bIsLunging = false;
}

void ASwordAndRunCharacter::DodgeEnd()
{
	Super::DodgeEnd();

	ActionState = EActionState::EAS_Unoccupied;
}

bool ASwordAndRunCharacter::CanAttack()
{
	return ActionState == EActionState::EAS_Unoccupied
		&& CharacterState != ECharacterState::ECS_Unequipped;
}

FVector ASwordAndRunCharacter::GetTranslationWarpTarget()
{
	if (CurrentLockOnTarget == nullptr) return FVector();

	const FVector CombatTargetLocation = CurrentLockOnTarget->GetActorLocation();
	const FVector Location = GetActorLocation();

	FVector TargetToMe = (Location - CombatTargetLocation).GetSafeNormal();
	TargetToMe *= WarpTargetDistance;

	return CombatTargetLocation + TargetToMe;
}

FVector ASwordAndRunCharacter::GetRotationWarpTarget()
{
	if (CurrentLockOnTarget)
	{
		return CurrentLockOnTarget->GetActorLocation();
	}

	return FVector();
}

bool ASwordAndRunCharacter::CanDisarm()
{
	return ActionState == EActionState::EAS_Unoccupied &&
		CharacterState != ECharacterState::ECS_Unequipped &&
		EquipMontage;
}

bool ASwordAndRunCharacter::CanArm()
{
	return ActionState == EActionState::EAS_Unoccupied &&
		CharacterState == ECharacterState::ECS_Unequipped &&
		EquippedWeapon;
}

void ASwordAndRunCharacter::Disarm()
{
	PlayEquipMontage(FName("Unequip"));
	CharacterState = ECharacterState::ECS_Unequipped;
	ActionState = EActionState::EAS_EquippingWeapon;

	//UE_LOG(LogTemp, Log, TEXT("Unequipping weapon."));
}

void ASwordAndRunCharacter::Arm()
{
	PlayEquipMontage(FName("Equip"));

	if (EquippedWeapon && EquippedWeapon->GetWeaponType() == EWeaponType::EWT_OneHandedWeapon)
	{
		CharacterState = ECharacterState::ECS_EquippedOneHandedWeapon;

		//UE_LOG(LogTemp, Log, TEXT("Arming one-handed weapon."));
	}
	else
	{
		CharacterState = ECharacterState::ECS_EquippedTwoHandedWeapon;

		//UE_LOG(LogTemp, Log, TEXT("Arming two-handed weapon."));
	}

	ActionState = EActionState::EAS_EquippingWeapon;
}

void ASwordAndRunCharacter::PlayEquipMontage(const FName& SectionName)
{
	TObjectPtr<UAnimInstance> AnimInstance = GetMesh()->GetAnimInstance();
	if(AnimInstance && EquipMontage)
	{
		AnimInstance->Montage_Play(EquipMontage);
		AnimInstance->Montage_JumpToSection(SectionName, EquipMontage);
	}
}

void ASwordAndRunCharacter::Die_Implementation()
{
	Super::Die_Implementation();

	ActionState = EActionState::EAS_Dead;
	DisableMeshCollision();

	FTimerHandle RestartTimer;
	GetWorldTimerManager().SetTimer(RestartTimer, this, &ASwordAndRunCharacter::RestartLevel, 3.0f);

	
}

void ASwordAndRunCharacter::RestartLevel()
{
	UWorld* World = GetWorld();
	if (World)
	{
		FName CurrentLevelName = *World->GetName();
		UGameplayStatics::OpenLevel(World, CurrentLevelName);
	}
}

bool ASwordAndRunCharacter::HasEnoughStamina()
{
	return Attributes && Attributes->GetStamina() > Attributes->GetDodgeCost();
}

bool ASwordAndRunCharacter::IsOccupied()
{
	return ActionState != EActionState::EAS_Unoccupied;
}

void ASwordAndRunCharacter::WeaponTypeMontage()
{
	if (EquippedWeapon->GetWeaponType() == EWeaponType::EWT_OneHandedWeapon)
	{
		PlayAttackMontage();
	}

	else if (EquippedWeapon->GetWeaponType() == EWeaponType::EWT_TwoHandedWeapon) 
	{
		PlayTwoHandedAttackMontage();
	}
}

void ASwordAndRunCharacter::AttachWeaponToBack()
{
	if (EquippedWeapon && EquippedWeapon->GetWeaponType() == EWeaponType::EWT_OneHandedWeapon)
	{
		EquippedWeapon->AttachMeshToSocket(GetMesh(), FName("SpineSocket"));

	}
	else if(EquippedWeapon && EquippedWeapon->GetWeaponType() == EWeaponType::EWT_TwoHandedWeapon)
	{
		EquippedWeapon->AttachMeshToSocket(GetMesh(), FName("SpineSocketTwoHanded"));
	}
}

void ASwordAndRunCharacter::AttachWeaponToHand()
{
	if (EquippedWeapon && EquippedWeapon->GetWeaponType() == EWeaponType::EWT_OneHandedWeapon)
	{
		EquippedWeapon->AttachMeshToSocket(GetMesh(), FName("RightHandSocket"));
	}
	else
	{
		EquippedWeapon->AttachMeshToSocket(GetMesh(), FName("TwoHandedSocket"));
	}
}

void ASwordAndRunCharacter::FinishEquipping()
{
	ActionState = EActionState::EAS_Unoccupied;
}

void ASwordAndRunCharacter::HitReactEnd()
{
	ActionState = EActionState::EAS_Unoccupied;
}

bool ASwordAndRunCharacter::IsUnoccupied()
{
	return ActionState == EActionState::EAS_Unoccupied;
}

void ASwordAndRunCharacter::InitializeSwordAndRunOverlay()
{
	APlayerController* PlayerController = Cast<APlayerController>(GetController());
	if (PlayerController)
	{
		ASwordAndRunHUD* SwordAndRunHUD = Cast<ASwordAndRunHUD>(PlayerController->GetHUD());

		if (SwordAndRunHUD)
		{
			SwordAndRunOverlay = SwordAndRunHUD->GetSwordAndRunOverlay();

			if (SwordAndRunOverlay && Attributes)
			{
				SwordAndRunOverlay->SetHealthBarPercent(Attributes->GetHealthPercent());
				SwordAndRunOverlay->SetStaminaBarPercent(1.f);
				SwordAndRunOverlay->SetGold(0);
				SwordAndRunOverlay->SetSouls(0);
			}
		}
	}
}

void ASwordAndRunCharacter::SetHUDHealth()
{
	if (SwordAndRunOverlay)
	{
		SwordAndRunOverlay->SetHealthBarPercent(Attributes->GetHealthPercent());
	}
}

void ASwordAndRunCharacter::OnLockOnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor != this && OtherActor->ActorHasTag(FName("Enemy")))
	{
		LockOnTargets.AddUnique(OtherActor);
		UE_LOG(LogTemp, Warning, TEXT("Adding %s to array"), *OtherActor->GetName());
	}
}

void ASwordAndRunCharacter::OnLockOnSphereEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor && OtherActor->ActorHasTag(FName("Enemy"))) 
	{
		UE_LOG(LogTemp, Warning, TEXT("bIsLockedOn: %s"), bIsLockedOn ? TEXT("true") : TEXT("false"));
		LockOnTargets.Remove(OtherActor);
		UE_LOG(LogTemp, Warning, TEXT("Removing %s from array"), *OtherActor->GetName())
		HideLockOnIndicator();
		ClearLockOnTarget();
	}
}


