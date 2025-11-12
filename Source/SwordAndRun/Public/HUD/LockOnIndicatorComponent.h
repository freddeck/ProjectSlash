// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/WidgetComponent.h"
#include "LockOnIndicatorComponent.generated.h"

/**
 * 
 */
UCLASS()
class SWORDANDRUN_API ULockOnIndicatorComponent : public UWidgetComponent
{
	GENERATED_BODY()

public:

	
private:
	UPROPERTY()
	class ULockOnIndicator* LockOnIndicator;
};
