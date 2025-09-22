// Fill out your copyright notice in the Description page of Project Settings.


#include "Gun.h"
#include "Components/SkeletalMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"
#include "Engine/DamageEvents.h"


// Sets default values
AGun::AGun()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	Mesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Root);

	PrimaryActorTick.bCanEverTick = false;
	MaxAmmo = 30;
	CurrentAmmo = MaxAmmo;
	PlayerController = nullptr;
	WeaponInputComponent = nullptr;
}

// Called when the game starts or when spawned
void AGun::BeginPlay()
{
	Super::BeginPlay();

	if(PlayerController)
	{
		EnableInput(PlayerController);
		WeaponInputComponent = InputComponent;
		if(WeaponInputComponent)
		{
			WeaponInputComponent->BindKey(EKeys::R, IE_Pressed, this, &AGun::OnReloadInput);
		}
	}
}

// Called every frame
void AGun::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AGun::PullTrigger()
{
	UGameplayStatics::SpawnEmitterAttached(MuzzleFlash, Mesh, TEXT("Muzzle"));

	APawn* OwnerPawn = Cast<APawn>(GetOwner());
	if (OwnerPawn == nullptr) return;
	AController* OwnerController = OwnerPawn->GetController();
	if (OwnerController == nullptr) return;

	FVector Location;
	FRotator Rotation;
	OwnerController->GetPlayerViewPoint(Location, Rotation);

	FVector End = Location + Rotation.Vector() * MaxRange;

	FHitResult Hit;

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);
	Params.AddIgnoredActor(GetOwner());

	bool bSuccess = GetWorld()->LineTraceSingleByChannel(Hit, Location, End, ECollisionChannel::ECC_GameTraceChannel1, Params);

	if (bSuccess)
	{
		AActor* HitActor = Hit.GetActor();
		if (HitActor == nullptr) return;

		//DrawDebugPoint(GetWorld(), Hit.Location, 20, FColor::Red, true);
		FVector ShotDirection = Rotation.Vector();
		UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), ImpactEffect, Hit.Location, (-ShotDirection).Rotation());

		FPointDamageEvent DamageEvent(Damage, Hit, ShotDirection, nullptr);
		HitActor->TakeDamage(Damage, DamageEvent, OwnerController, this);

	}

	void AGun::Fire()
	{
		if(CurrentAmmo > 0)
		{
			CurrentAmmo--;
			if(GEngine)
			{
				FString Msg = FString::Printf(TEXT("Sparo! Munizioni rimanenti: %d"), CurrentAmmo);
				GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, Msg);
			}
		}
		else
		{
			if(GEngine)
			{
				GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, TEXT("Nessuna munizione. Premi R per ricaricare."));
			}
		}
	}

	void AGun::Reload()
	{
		CurrentAmmo = MaxAmmo;
		if(GEngine)
		{
			FString Msg = FString::Printf(TEXT("Ricaricato. Munizioni: %d"), CurrentAmmo);
			GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Cyan, Msg);
		}
	}

	void AGun::OnReloadInput()
	{
		if(CurrentAmmo == 0)
		{
			Reload();
		}
		else
		{
			if(GEngine)
			{
				GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, TEXT("Non puoi ricaricare finché non finisci le munizioni."));
			}
		}
	}
	//DrawDebugCamera(GetWorld(), Location, Rotation, 90, 2, FColor::Green, true);
}

