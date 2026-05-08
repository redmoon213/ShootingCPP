// Fill out your copyright notice in the Description page of Project Settings.


#include "EnemyActor.h"

#include "EngineUtils.h"
#include "PlayerPawn.h"
#include "ShootingGameModeBase.h"
#include "Components/BoxComponent.h"


// Sets default values
AEnemyActor::AEnemyActor()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	//박스 콜리전 컴포넌트 생성
	boxComp = CreateDefaultSubobject<UBoxComponent>(TEXT("My Box Component"));
	//생성한 박스 콜리전 컴포넌트를 최상단 컴포넌트로 설정
	SetRootComponent(boxComp);
	
	//스태틱 메시 컴포넌트 생성
	meshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("My Mesh Component"));
	//생성된 스태틱 메시 컴포넌트를 박스 콜리전 자식으로 설정
	meshComp->SetupAttachment(boxComp);
	
	//박스 콜라이더 크기를 50x50x50으로 설정
	FVector boxSize = FVector(50.f, 50.f, 50.f);
	boxComp->SetBoxExtent(boxSize);
	
	// 충돌 채널에 이름표 붙여줌 
	boxComp->SetCollisionProfileName(TEXT("Enemy"));
	
}

// Called when the game starts or when spawned
void AEnemyActor::BeginPlay()
{
	Super::BeginPlay();
	
	// 1~100 사이 임의 값 추첨
	int32 drawResult = FMath::RandRange(1, 100);
	if (drawResult <= traceRate)
	{
		// 플레이어 추적을 위한 벡터 탐색 반복 TActorIterator 활용
		// for(TActorIterator<T:찾으려는 클래스> 위치포인터변수; 변수 이름; ++변수증감식) {실행부}
		for (TActorIterator<APlayerPawn> player(GetWorld()); player ; ++player)
		{
			//찾은 액터의 이름이 BP_PlayerPawn인지 체크 
			if (player->GetName().Contains(TEXT("BP_PlayerPawn")))
			{
				// 찾은 플레이어에의 방향을 구하기 
				dir = player->GetActorLocation() - GetActorLocation();
				dir.Normalize();
			}
			
		}
		
	}
	
	else 
	{
		// 그냥 직진
		dir = GetActorForwardVector();
	}
	
	// OnComponentBeginOverlap 델리게이트에 OnEnemyOverlap() 함수를 등록
	// "Overlap" 상황이 발생하면 등록된 함수를 호출하라고 엔진에 등록하는 과정
	boxComp->OnComponentBeginOverlap.AddDynamic(this, &AEnemyActor::OnEnemyOverlap);
	
}



void AEnemyActor::OnEnemyOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* otherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// 충돌한 상대 액터를 APlayerPawn 클래스로 변환
	APlayerPawn* player = Cast<APlayerPawn>(OtherActor);
	// 충돌한 플레이어 제거
	if (player != nullptr)
	{
		player->Destroy();
		
		// 게임 오버 메뉴 출력 (ShowMenu() 함수 호출)
		AShootingGameModeBase* currentGameModeBase = Cast<AShootingGameModeBase>(GetWorld()->GetAuthGameMode());
		if (currentGameModeBase != nullptr)
		{
			currentGameModeBase->ShowMenu();
		}
	
	}
	// 적 자신도 제거 
	Destroy();
}



// Called every frame
void AEnemyActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	// 정해진 방향으로 적이 이동
	FVector newLocation = GetActorLocation() + dir * moveSpeed * DeltaTime;
	SetActorLocation(newLocation);
}

