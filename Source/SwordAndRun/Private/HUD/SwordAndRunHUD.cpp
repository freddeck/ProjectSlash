// Fill out your copyright notice in the Description page of Project Settings.


#include "HUD/SwordAndRunHUD.h"
#include "HUD/SwordAndRunOverlay.h"

void ASwordAndRunHUD::BeginPlay()
{
	Super::BeginPlay();

	UWorld* World = GetWorld();

	if (World)
	{
		APlayerController* Controller = World->GetFirstPlayerController();
		if (Controller && SwordAndRunOverlayClass)
		{
			SwordAndRunOverlay = CreateWidget<USwordAndRunOverlay>(Controller, SwordAndRunOverlayClass);
			SwordAndRunOverlay->AddToViewport();
		}
	}
}