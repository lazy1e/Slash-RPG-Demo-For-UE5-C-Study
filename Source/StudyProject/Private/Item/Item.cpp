#include "Item/Item.h"
#include "StudyProject/StudyProject.h"
#include "StudyProject/DebugMacros.h"
#include "Components/SphereComponent.h"
#include "NiagaraComponent.h"
#include "Interface/PickUpInterface.h"
#include "NiagaraFunctionLibrary.h"
#include "Kismet/GameplayStatics.h"


AItem::AItem()
{
	// 物品基类构造：网格体作根组件(无碰撞)，球体用于拾取检测，Niagara用于特效
	PrimaryActorTick.bCanEverTick = true;

	ItemMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ItemMeshComponent"));
	ItemMesh->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	ItemMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	RootComponent = ItemMesh;

	SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
	SphereComponent->SetupAttachment(GetRootComponent());

	NiagaraEffect = CreateDefaultSubobject<UNiagaraComponent>(TEXT("NiagaraEffect"));
	NiagaraEffect->SetupAttachment(GetRootComponent());
}


void AItem::BeginPlay()
{
	Super::BeginPlay();

	// 绑定球体碰撞的进入/离开事件
	SphereComponent->OnComponentBeginOverlap.AddDynamic(this, &AItem::OnSphereOverlapBegin);
	SphereComponent->OnComponentEndOverlap.AddDynamic(this, &AItem::OnSphereEndOverlap);
}

float AItem::TransformSin()
{
	// 正弦振荡：用于物品悬浮动画的Z轴偏移计算
	return  Amplitude * FMath::Sin(RunningTime * TimeConstant);
}

float AItem::TransformCosin()
{
	// 余弦振荡：预留的正交悬浮计算
	return Amplitude * FMath::Cos(RunningTime * TimeConstant);
}

void AItem::OnSphereOverlapBegin(UPrimitiveComponent* OverlappedComponnent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// 角色进入拾取范围：通过IPickUpInterface通知角色设置重叠物品
	IPickUpInterface* PickupInterface = Cast<IPickUpInterface>(OtherActor);
	if (PickupInterface)
	{
		PickupInterface->SetOverlappingItem(this);
	}

}

void AItem::OnSphereEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	// 角色离开拾取范围：清除角色的重叠物品引用
	IPickUpInterface* PickupInterface = Cast<IPickUpInterface>(OtherActor);
	if (PickupInterface)
	{
		PickupInterface->SetOverlappingItem(nullptr);
	}
}

void AItem::SpawnPickupSystem()
{
	// 在物品位置生成Niagara拾取粒子特效
	if (PickupEffect)
	{
		UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			this,
			PickupEffect,
			GetActorLocation()
		);
	}
}

void AItem::SpawnPickupSound()
{
	// 在物品位置播放拾取音效
	if (PickupSound)
	{
		UGameplayStatics::PlaySoundAtLocation(
			this,
			PickupSound,
			GetActorLocation()
		);
	}
}

void AItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	// 悬浮状态时按正弦波上下浮动
	RunningTime += DeltaTime; 
	//float MovementRate = 50.f;// 每秒移动距离50cm
	//float RotationRate = 45.f;// 每秒旋转角度45度
	// 移动偏移量等于 MovementRate * DeltaTime (cm/s * s/frame) = cm/frame 就等于50cm每帧
	//AddActorWorldOffset(FVector(MovementRate * DeltaTime, 0.f, 0.f));// 与帧率无关，速度保持不变
	//AddActorWorldRotation(FRotator(0.f,RotationRate * DeltaTime,0.f));


	//float DeltaZ = Amplitude * FMath::Sin(RunningTime * TimeConstant);
	//AddActorWorldOffset(FVector(0.f, 0.f, DeltaZ));// 按正弦波上下移动

	//DRAW_SPHERE_SingleFrame(GetActorLocation());// 每帧绘制一个Debug Sphere 
	//DRAW_VECTOR_SingleFreame(GetActorLocation(), GetActorLocation() + GetActorForwardVector() * 100.f);

	//FVector AvgVector = AVG<FVector>(GetActorLocation(), FVector::ZeroVector);
	//DRAW_POINT_SingleFrame(AvgVector);


	if (ItemState == EItemState::EIS_Hovering)
	{
		const float Z =  TransformSin();
		AddActorWorldOffset(FVector(0.f, 0.f, Z));// 按正弦波上下移动，产生悬浮效果
	}
	

}

