#include "BreakableActor/BreakableActor.h"
#include "GeometryCollection/GeometryCollectionComponent.h"
#include "Enemy/Enemy.h"
#include "Item/Treasure.h"
#include "Components/CapsuleComponent.h"

// 可破碎物体构造：以 GeometryCollection 为根组件（支持 Chaos 物理破碎）
// Capsule 组件只阻挡 Pawn 通道，防止角色穿过但其他碰撞忽略
ABreakableActor::ABreakableActor()
{
	PrimaryActorTick.bCanEverTick = false;

	GeometryCollection = CreateDefaultSubobject<UGeometryCollectionComponent>(TEXT("GeometryCollection"));
	SetRootComponent(GeometryCollection);
	GeometryCollection->SetGenerateOverlapEvents(true);
	GeometryCollection->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera, ECollisionResponse::ECR_Ignore);

	Capsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));
	Capsule->SetupAttachment(GetRootComponent());
	Capsule->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	Capsule->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Block);

}

void ABreakableActor::BeginPlay()
{
	Super::BeginPlay();
	
}

// 受击响应：bBroken 防止重复破碎，从 TreasureClasses 数组中随机选取掉落物在上方生成
void ABreakableActor::GetHit_Implementation(const FVector& ImpactPoint, AActor* Hitter)
{
	if (bBroken) return;
	bBroken = true;

	UWorld* World = GetWorld();
	if (World && TreasureClasses.Num() > 0) 
	{
		FVector Location = GetActorLocation();
		Location.Z += 75.f;
		
		const int32 Selection = FMath::RandRange(0, TreasureClasses.Num() - 1);
		World->SpawnActor<ATreasure>(TreasureClasses[Selection], Location, GetActorRotation());
	}
}	

