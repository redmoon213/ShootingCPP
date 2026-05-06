// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CodingTestActor.generated.h"

UCLASS()
class ACodingTestActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ACodingTestActor();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	
private:
	
public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	//기본 자료형 변수들 선언
	
	//아래 4종류가 많이 쓰임
	
	UPROPERTY(EditAnywhere) // 블루프린트 설정창 OK, 레벨에 배치된 액터(인스턴스) OK
	int32 myNum = 30;
	
	UPROPERTY(VisibleAnywhere)  // 코드에서만 수정할 수 있고, 에디터에서는 값은 볼 수 있지만 수정 불가 
	float myFloat = 3.14f;
	
	UPROPERTY(BlueprintReadWrite)	// 블루프린트 이벤트그래프에서 읽기쓰기 모두 가능
	int32 myNum2 = 10;
	
	UPROPERTY(BlueprintReadOnly) // 블루프린트 이벤트그래프에서 읽기만 가능 
	int32 myNum3 = 20;
	
	
	UPROPERTY(EditInstanceOnly)  // 레벨에 배치된 액터(인스턴스)에서만 수정 가능
	FString name = TEXT("홍길동");
	
	UPROPERTY(EditDefaultsOnly) //블루프린트 설정에서만 수정 가능
	bool isReady = false;

	
	
	
	//함수 선언
	UFUNCTION(BlueprintCallable) // 블루프린트에서 해당 함수를 가져다 쓸 수 있게 하는 매크로
	int32 AddCustom(int32 a, int32 b);
	
	
};
