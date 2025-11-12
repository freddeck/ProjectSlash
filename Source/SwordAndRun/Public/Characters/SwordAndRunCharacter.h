// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputActionValue.h"
#include "BaseCharacter.h"
#include "CharacterTypes.h"
#include "Interfaces/PickUpInterface.h"
#include "SwordAndRunCharacter.generated.h"

struct FInputActionValue;
class UInputMappingContext;
class UInputAction;
class USpringArmComponent;
class UCameraComponent;
class UGroomComponent;
class AItem;
class UAnimMontage;
class USphereComponent;
class USwordAndRunOverlay;
class ASoul;
class ATreasure;

UCLASS()
class SWORDANDRUN_API ASwordAndRunCharacter : public ABaseCharacter, public IPickUpInterface
{
	GENERATED_BODY()

public:
	ASwordAndRunCharacter();
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void Jump() override;
	virtual void GetHit_Implementation(const FVector& ImpactPoint, AActor* Hitter) override;
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;
	virtual void SetOverLappingItem(class AItem* Item) override;
	virtual void AddSouls(ASoul* Soul) override;
	virtual void AddGold(ATreasure* Treasure) override;
	virtual void AddHealth(APotion* Potion) override;


protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input")
	TObjectPtr<UInputMappingContext> SwordAndRunContext;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input")
	TObjectPtr<UInputAction> MovementAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> EquipAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> AttackAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> LockOnAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputAction> DodgeAction;

	/*
	* Input functions
	*/
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void EKeyPressed();
	virtual void Attack() override;
	void Dodge();
	/* Combat */
	/* <ABaseCharacter> */
	void EquipWeapon(TObjectPtr<AWeapon> Weapon);
	virtual void AttackEnd() override;
	virtual void DodgeEnd() override;
	virtual bool CanAttack() override;
	virtual FVector GetTranslationWarpTarget() override;
	virtual FVector GetRotationWarpTarget() override;
	virtual void Die_Implementation() override;
	bool HasEnoughStamina();
	bool IsOccupied();
	/* </ABaseCharacter> */
	bool CanDisarm();
	bool CanArm();
	void Disarm();
	void Arm();

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat|Lunging")
	float AttackLungeDistance = 400.f;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Combat|Lunging")
	float AttackLungeSpeed = 2000.f;

	FVector LungeTargetLocation;
	bool bIsLunging = false;

	void HandleLungeMovement(float DeltaTime);
	void BeginLunge();
	UFUNCTION()
	void RestartLevel();

	/*
	* Animation montage functions
	*/
	void PlayEquipMontage(const FName& SectionName);
	void WeaponTypeMontage();
	UFUNCTION(BlueprintCallable)
	void AttachWeaponToBack();
	UFUNCTION(BlueprintCallable)
	void AttachWeaponToHand();

	UFUNCTION(BlueprintCallable)
	void FinishEquipping();

	UFUNCTION(BlueprintCallable)
	void HitReactEnd();
	/*
	* LockOn functionality
	*/
	UFUNCTION()
	void OnLockOnSphereBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	UFUNCTION()
	void OnLockOnSphereEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	void LockOn();
	void SelectLockOnTarget();
	void HideLockOnIndicator();
	void ShowLockOnIndicator();
	void ClearLockOnTarget();
	void EnableCharacterRotation();
	void UpdateLockOnCameraRotation(float DeltaTime);

	void DisableCharacterRotation();
private:
	bool IsUnoccupied();
	void InitializeSwordAndRunOverlay();
	void SetHUDHealth();
	/* Character Components */
	UPROPERTY(VisibleAnywhere, Category="Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, Category="Camera")
	TObjectPtr<UCameraComponent> ViewCamera;

	UPROPERTY(VisibleAnywhere, Category = "Hair")
	TObjectPtr<UGroomComponent> Hair;

	UPROPERTY(VisibleAnywhere, Category = "Hair")
	TObjectPtr<UGroomComponent> Eyebrows;

	UPROPERTY(VisibleInstanceOnly)
	TObjectPtr<AItem> OverlappingItem;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USphereComponent> LockOnSphere;

	UPROPERTY(VisibleAnywhere, Category = "LockOn")
	TArray<AActor*> LockOnTargets;

	UPROPERTY(VisibleAnywhere, Category = "LockOn")
	AActor* CurrentLockOnTarget = nullptr;

	UPROPERTY(BlueprintReadOnly, Category = "LockOn", meta = (AllowPrivateAccess = "true"))
	bool bIsLockedOn = false;
	/**
	* Animation Montages
	*/
	UPROPERTY(EditDefaultsOnly, Category = "Montages")
	TObjectPtr<UAnimMontage> EquipMontage;

	ECharacterState CharacterState = ECharacterState::ECS_Unequipped;

	UPROPERTY(BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	EActionState ActionState = EActionState::EAS_Unoccupied;

	USwordAndRunOverlay* SwordAndRunOverlay;

public:
	//Public getter for the CharacterState
	FORCEINLINE ECharacterState GetCharacterState() const { return CharacterState; }

	//Public getter for ActionState
	FORCEINLINE EActionState GetActionState() const { return ActionState; }
};
