// Fill out your copyright notice in the Description page of Project Settings.

#include "TangoHuntGameMode.h"
#include "EngineUtils.h"
#include "GameFramework/Controller.h"
#include "ShooterAIController.h"

void ATangoHuntGameMode::BeginPlay()
{
	Super::BeginPlay();
	if(EnemyClass)
	{
		GetWorld()->GetTimerManager().SetTimer(SpawnTimerHandle, this, &ATangoHuntGameMode::SpawnEnemy, SpawnInterval, true, 0.0f);
		GetWorld()->GetTimerManager().SetTimer(DurationTimerHandle, this, &ATangoHuntGameMode::StopSpawning, TotalDuration, false);
	}
}

void ATangoHuntGameMode::PawnKilled(APawn* PawnKilled)
{
	Super::PawnKilled(PawnKilled);

	APlayerController* PlayerController = Cast<APlayerController>(PawnKilled->GetController());
	if (PlayerController != nullptr)
	{
		EndGame(false);
	}


	for (AShooterAIController* Controller : TActorRange<AShooterAIController>(GetWorld()))
	{
		if (!Controller->IsDead())
		{
			return;
		}
	}

	EndGame(true);
}

void ATangoHuntGameMode::EndGame(bool bIsPlayerWinner)
{
	for (AController* Controller : TActorRange<AController>(GetWorld()))
	{
		bool bIsWinner = Controller->IsPlayerController() == bIsPlayerWinner;
		Controller->GameHasEnded(Controller->GetPawn(), bIsWinner);
	}
}

void ATangoHuntGameMode::SpawnEnemy()
{
	FVector Location = EnemySpawnLocation->GetActorLocation();
	FRotator Rotation = EnemySpawnLocation->GetActorRotation();
	GetWorld()->SpawnActor<AActor>(EnemyClass, Location, Rotation);
}

void ATangoHuntGameMode::StopSpawning()
{
	GetWorld()->GetTimerManager().ClearTimer(SpawnTimerHandle);
}

