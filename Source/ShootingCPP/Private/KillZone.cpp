// Fill out your copyright notice in the Description page of Project Settings.


#include "KillZone.h"

#include "Components/BoxComponent.h"


// Sets default values
AKillZone::AKillZone()
{
	// Tick()이 필요 없는 액터에는 false로 설정해두기
	PrimaryActorTick.bCanEverTick = false;
	
	boxComp = CreateDefaultSubobject<UBoxComponent>(TEXT("My Box Component"));
	SetRootComponent(boxComp);
	
	//박스 사이즈 결정
	FVector boxSize = FVector(50.0f, 2000.0f, 50.0f);
	boxComp->SetBoxExtent(boxSize);
	
	//박스 모빌리티를 고정으로 설정
	boxComp->SetMobility(EComponentMobility::Static);
	
	//콜리전 프리셋을 가져와서 설정
	boxComp->SetCollisionProfileName(TEXT("KillZone"));
	
	
}

// Called when the game starts or when spawned
void AKillZone::BeginPlay()
{
	Super::BeginPlay();
	
	boxComp->OnComponentBeginOverlap.AddDynamic(this, &AKillZone::OnKillZoneOverlap);
	
}


void AKillZone::OnKillZoneOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* otherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	OtherActor->Destroy();
}