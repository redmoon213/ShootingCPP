// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerPawn.h"

#include "Bullet.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Components/ArrowComponent.h"
#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"


// Sets default values
APlayerPawn::APlayerPawn()
{
	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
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
	
	//총구 컴포넌트 설정
	firePosition = CreateDefaultSubobject<UArrowComponent>(TEXT("Fire Position Component"));
	firePosition->SetupAttachment(boxComp);
	
	// 충돌 채널 설정 (C++에서 직접 하는 경우)
	// 채널/응답 조합이 복잡해질 가능성이 높아서 코드 가독성이 떨어져서 보통 언리얼에디터에서 프리셋으로 관리하는것이 용이함(관례적) 
	//boxComp->SetCollisionObjectType(ECollisionChannel::ECC_GameTraceChannel1); // Player 채널
	//boxComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	//boxComp->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	//Enemy 채널에 ignore로 설정
	//boxComp->SetCollisionResponseToChannel(ECollisionChannel::ECC_GameTraceChannel2, ECollisionResponse::ECR_Ignore);
	
	boxComp->SetCollisionProfileName(TEXT("Player"));  //이정도만 하면 됨 
}

// Called when the game starts or when spawned
void APlayerPawn::BeginPlay()
{
	Super::BeginPlay();
	
	APlayerController* pc = GetWorld()->GetFirstPlayerController();
	if (pc != nullptr)
	{
		//플레이어 컨트롤러로부터 입력 서브시스템 정보 가져오기
		UEnhancedInputLocalPlayerSubsystem* subsys =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(pc->GetLocalPlayer());
		if (subsys != nullptr)
		{
			subsys->AddMappingContext(imcPlayerInput, 0);
		}
	}
}

// Called every frame
void APlayerPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	// Tick 당, 매 프레임 마다 호출
	// 사용자 입력 키를 이용해서 
	FVector dir =FVector(0,h,v);
	dir.Normalize(); // 방향 벡터 길이가 1이 되도록 정규화(1로 제한)
	
	// y축(좌우) / z축(상하)를 분리하여 이동할 수 있도록 수정
	// 한축이 막혀도, 다른 축은 계속 이동할 수 있도록 처리하기 위해 분리	
	FVector newVector = dir * moveSpeed * DeltaTime;
	
	SetActorLocation(GetActorLocation() + FVector(0, newVector.Y, 0), true);
	SetActorLocation(GetActorLocation() + FVector(0, 0, newVector.Z), true);
}
//사용자가 키를 누를때 실행되며 h, v 변수를 재할당하는 함수
void APlayerPawn::OnInputHorizontal(const struct FInputActionValue& value)
{
	h = value.Get<float>();
}

void APlayerPawn::OnInputVertical(const struct FInputActionValue& value)
{
	v = value.Get<float>();
}

void APlayerPawn::Fire()
{
	// SpawnActor<T>() 
	// SpawnActor<생성하려는 액터클래스>(파일변수, 생성할 위치값, 생성할 방향회전값)
	
	ABullet* bullet = GetWorld()->SpawnActor<ABullet>(bulletFactory, 
		firePosition->GetComponentLocation(), 
		firePosition->GetComponentRotation());
	
	UGameplayStatics::PlaySound2D(GetWorld(), fireSound);
	
}



// Called to bind functionality to input
void APlayerPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	UEnhancedInputComponent* eic = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	
	if (eic != nullptr)
	{
		//BindAction() 함수 구성
		//BindAction(IA 이름, 입력이벤트타입,연결할 함수를 가지고 있는 클래스, 연결할 함수의 주소값 )
		eic->BindAction(iaHorizontal, ETriggerEvent::Triggered, this, &APlayerPawn::OnInputHorizontal);
		eic->BindAction(iaHorizontal, ETriggerEvent::Completed, this, &APlayerPawn::OnInputHorizontal);
		eic->BindAction(iaVertical, ETriggerEvent::Triggered, this, &APlayerPawn::OnInputVertical);
		eic->BindAction(iaVertical, ETriggerEvent::Completed, this, &APlayerPawn::OnInputVertical);
		eic->BindAction(iaFire, ETriggerEvent::Started, this, &APlayerPawn::Fire);
		
	}
}

