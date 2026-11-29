// Fill out your copyright notice in the Description page of Project Settings.


#include "Gun.h"

#include "Kismet/GameplayStatics.h"



// Sets default values
AGun::AGun()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	Mesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Mesh"));// 銃のスケルタルメッシュを生成
	Mesh->SetupAttachment(SceneRoot);// メッシュをSceneRootにアタッチして位置・回転を追従させる

	MuzzleFlashParticleSystem = CreateDefaultSubobject<UNiagaraComponent>(TEXT("MuzzleFlash"));// 銃のスケルタルメッシュを生成
	MuzzleFlashParticleSystem->SetupAttachment(Mesh);
}

// Called when the game starts or when spawned
void AGun::BeginPlay()
{
	Super::BeginPlay();
	
	MuzzleFlashParticleSystem->Deactivate();

	

	//UE_LOG(LogTemp, Display, TEXT("ennsyuurituha %f"), PI);
	//LOG_WARNING("This is Warning!!");//UE_LOG(LogTemp, Warning, TEXT(This is Warning!!))

}

// Called every frame
void AGun::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AGun::PullTrigger()
{
	MuzzleFlashParticleSystem->Activate(true);

	UGameplayStatics::PlaySoundAtLocation(GetWorld(), ShootSound, GetActorLocation());// 発砲音を再生

	if (OwnerController)
	{
		FVector ViewPointLocation;// プレイヤーの視点の位置を格納する変数
		FRotator ViewPointRotation;// プレイヤーの視点の回転を格納する変数
		OwnerController->GetPlayerViewPoint(ViewPointLocation, ViewPointRotation);// プレイヤーの視点の位置と回転を取得する

		FVector EndLocation = ViewPointLocation + ViewPointRotation.Vector() * MaxRange;

		FHitResult HitResult;

		FCollisionQueryParams Params;
		Params.AddIgnoredActor(this);// 銃自身を無視する
		Params.AddIgnoredActor(GetOwner());
		bool IsHit = GetWorld()->LineTraceSingleByChannel(HitResult, ViewPointLocation, EndLocation, ECC_GameTraceChannel2, Params);// プレイヤーの視点から銃の最大射程までの間にあるオブジェクトを検出する
		if (IsHit)
		{
			UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), ImpactParticleSystem, HitResult.ImpactPoint, HitResult.ImpactPoint.Rotation());// ヒットした場所にパーティクルを生成する

			UGameplayStatics::PlaySoundAtLocation(GetWorld(), ImpactSound, HitResult.ImpactPoint);//ヒットしたら着弾音を再生
			
			AActor* HitActor = HitResult.GetActor();
			if (HitActor)
			{
				UGameplayStatics::ApplyDamage(HitActor, BulletDamage, OwnerController, this, UDamageType::StaticClass());
			}
		}
	}
}

