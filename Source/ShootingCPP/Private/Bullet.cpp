// Fill out your copyright notice in the Description page of Project Settings.


#include "Bullet.h"

#include "EnemyActor.h"
#include "NiagaraFunctionLibrary.h"
#include "ShootingGameModeBase.h"
#include "Components/BoxComponent.h"
//#include "Kismet/GameplayStatics.h"


// Sets default values
ABullet::ABullet()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	// 박스 콜리전 컴포넌트 생성
	boxComp = CreateDefaultSubobject<UBoxComponent>(TEXT("My Box Component"));
	SetRootComponent(boxComp);
	// 콜라이더 크기를 50x50x50으로 설정
	FVector boxSize = FVector(50.0f,50.0f,50.0f);
	boxComp->SetBoxExtent(boxSize);
	// 스케일 조절 - 박스 크기를 총알 형태에 가깝도록 설정 (SetWorldScale3D) 
	boxComp->SetWorldScale3D(FVector(0.75f, 0.25f, 1.0f));
	
	// 스태틱 메시 컴포넌트 생성
	meshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("My Mesh Component"));
	meshComp->SetupAttachment(boxComp); // 스태틱 메시 컴포넌트를 박스의 자식 컴포넌트로 설정
	
	//충돌 채널에 이름표 설정
	boxComp->SetCollisionProfileName(TEXT("Bullet"));
}

// Called when the game starts or when spawned
void ABullet::BeginPlay()
{
	Super::BeginPlay();
	
	// OnComponentBeginOverlap 델리게이트에 OnBulletOverlap() 함수를 등록
	// "Overlap" 상황이 발생하면 등록된 함수를 호출하라고 엔진에 등록하는 과정
	boxComp->OnComponentBeginOverlap.AddDynamic(this, &ABullet::OnBulletOverlap);
}

void ABullet::OnBulletOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* otherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	//충돌한 상대 액터(AActor)를 AEnemyActor 클래스로 변환
	AEnemyActor* enemy = Cast<AEnemyActor>(OtherActor);
	if (enemy != nullptr)
	{
		//충돌 위치에 폭발 파티클 이펙트 스폰
		
		//구버전 Kismet을 이용할 때 
		//UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), explosionFX, GetActorTransform());
		
		//나이아가라 이펙트를 스폰
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), explosionFX, GetActorLocation());
		
		
		//적 파괴
		OtherActor->Destroy();
		
		//현재 게임모드 베이스 가져오기
		AGameModeBase* currentGameMode = GetWorld()->GetAuthGameMode();
		AShootingGameModeBase* currentGameModeBase = Cast<AShootingGameModeBase>(currentGameMode);
		if (currentGameModeBase != nullptr)
		{
			currentGameModeBase->AddScore(1);
			
		}
	}
	//총알 자신도 파괴
	Destroy();
}


// Called every frame
void ABullet::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	// 총알이 이동될 위치를 계산하여 저장
	// GetActorForwardVector() : 액터가 바라보고있는 전방 방향을 반환함, 전방 이동을 위한 방향을 구해서 가져옴
	FVector newLocation = GetActorLocation() + GetActorForwardVector() * moveSpeed * DeltaTime;
	// 계산된 위치 좌표를 액터의 새 좌표로 틱당 넣어주기
	SetActorLocation(newLocation);
	
}

