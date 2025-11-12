// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "SwordAndRunHUD.generated.h"

class USwordAndRunOverlay;

UCLASS()
class SWORDANDRUN_API ASwordAndRunHUD : public AHUD
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

private:
	
	UPROPERTY(EditDefaultsOnly, Category = "SwordAndRun")
	TSubclassOf<USwordAndRunOverlay> SwordAndRunOverlayClass;
	
	UPROPERTY()
	USwordAndRunOverlay* SwordAndRunOverlay;

public:
	FORCEINLINE USwordAndRunOverlay* GetSwordAndRunOverlay() const { return SwordAndRunOverlay; }
};
