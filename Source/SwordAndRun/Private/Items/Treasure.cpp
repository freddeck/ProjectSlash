// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/Treasure.h"
#include "Interfaces/PickUpInterface.h"
#include "TimerManager.h"

void ATreasure::BeginPlay()
{
	Super::BeginPlay();

	bCanBePickedUp = false;
	GetWorldTimerManager().SetTimer(PickUpTimerHandle, this, &ATreasure::EnablePickup, PickUpDelay);

}

void ATreasure::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!bCanBePickedUp) return;

	IPickUpInterface* PickUpInterface = Cast<IPickUpInterface>(OtherActor);
	if (PickUpInterface)
	{
		PickUpInterface->AddGold(this);

		SpawnPickUpSound();
		Destroy();
	}
}

void ATreasure::EnablePickup()
{
	bCanBePickedUp = true;
}

