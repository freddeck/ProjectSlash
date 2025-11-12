// Fill out your copyright notice in the Description page of Project Settings.


#include "Items/Potion.h"
#include "Interfaces/PickupInterface.h"

APotion::APotion()
{
	PotionBottle = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PotionBottleMesh"));
	PotionBottle->SetupAttachment(GetRootComponent());
	PotionLiquid = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PotionLiquidMesh"));
	PotionLiquid->SetupAttachment(GetRootComponent());
}

void APotion::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	IPickUpInterface* PickUpInterface = Cast<IPickUpInterface>(OtherActor);
	if (PickUpInterface) 
	{
		UE_LOG(LogTemp, Warning, TEXT("Overlapping with Potion"));
		PickUpInterface->AddHealth(this);
		SpawnPickUpSound();
		Destroy();
	}

}