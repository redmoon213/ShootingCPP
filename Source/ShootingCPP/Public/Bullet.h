// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Bullet.generated.h"

UCLASS()
class SHOOTINGCPP_API ABullet : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ABullet();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	//박스 충돌체 콜리전 박스 포인터 변수 선언
	UPROPERTY(EditAnywhere)
	class UBoxComponent* boxComp;
	
	//충돌체 메시 퐁니터 변수 선언
	UPROPERTY(EditAnywhere)
	class UStaticMeshComponent* meshComp;
	
	// 총알 이동속도 변수 선언
	UPROPERTY(EditAnywhere)
	float moveSpeed = 800.0f;
	
	//폭발 파티클 이펙트 변수 선언 구버전 키스멧 이용할 때 
	//UPROPERTY(EditAnywhere)
	//class UParticleSystem* explosionFX;
	
	//폭발 나이아가라 시스템 이펙트
	UPROPERTY(EditAnywhere)
	class UNiagaraSystem* explosionFX;
	
	// 충돌이벤트 함수 정의 (OnComponentBeginOverlap 델리게이트에 등록할 함수)
	UFUNCTION()
	void OnBulletOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* otherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);	
	
		
	
};
