// Fill out your copyright notice in the Description page of Project Settings.


#include "ShootingGameModeBase.h"
#include "MenuWidget.h"
#include "MainWidget.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"

void AShootingGameModeBase::AddScore(int32 point)
{
	UE_LOG(LogTemp, Warning, TEXT("test"));
	currentScore += point;
	PrintScore();
}

void AShootingGameModeBase::BeginPlay()
{
	Super::BeginPlay();
	
	//mainWidget BP파일을 메모리에 로드
	mainUI = CreateWidget<UMainWidget>(GetWorld(), mainWidget);

	// 위젯이 메모리에 로드되면 뷰포트에 출력
	if (mainUI != nullptr)
	{
		mainUI->AddToViewport();
	}
}

// 현재 점수를 위젯에 전달, 출력하는 함수
void AShootingGameModeBase::PrintScore()
{
	if (mainUI != nullptr)
	{
		mainUI->scoreData->SetText(FText::AsNumber(currentScore));
	}
}

// 게임 오버시 메뉴 위젯을 화면에 출력하는 함수
void AShootingGameModeBase::ShowMenu()
{
	if (menuWidget != nullptr)
	{
		//특정 시점에 (게임오버 되었을 때) 호출되어서 생성되도록 함
		menuUI = CreateWidget<UMenuWidget>(GetWorld(), menuWidget);
		
		if (menuUI != nullptr)
		{
			menuUI->AddToViewport();
			// 메뉴 등장 시 게임을 일시정지
			UGameplayStatics::SetGamePaused(GetWorld(), true);
			// 컨트롤에서 마우스 커서 보이게 하기
			GetWorld()->GetFirstPlayerController()->SetShowMouseCursor(true);
		}
	}
}
