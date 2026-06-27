#include "Item/Weapons/Weapon.h"
#include "Characters/MyCharacter.h"
#include "Kismet/GameplayStatics.h"
#include "Components/SphereComponent.h"
#include "Components/BoxComponent.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Interface/HitInterface.h"
#include "NiagaraComponent.h"


AWeapon::AWeapon()
{
	// 武器构造：创建攻击盒体WeaponBox和BoxTrace起止位置组件，默认关闭碰撞
	WeaponBox = CreateDefaultSubobject<UBoxComponent>(TEXT("WeaponBox"));
	WeaponBox->SetupAttachment(GetRootComponent());
	WeaponBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	WeaponBox->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Overlap);
	WeaponBox->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Ignore);

	BoxTraceStart = CreateDefaultSubobject<USceneComponent>(TEXT("Box Trace Start"));
	BoxTraceStart->SetupAttachment(GetRootComponent());
	BoxTraceEnd = CreateDefaultSubobject<USceneComponent>(TEXT("Box Trace End"));
	BoxTraceEnd->SetupAttachment(GetRootComponent());
}

void AWeapon::BeginPlay()
{
	Super::BeginPlay();

	// 绑定武器盒体的重叠事件回调
	WeaponBox->OnComponentBeginOverlap.AddDynamic(this, &AWeapon::OnBoxOverlap);

}

void AWeapon::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AWeapon::Equip(USceneComponent* Inparent, FName InSocketName, AActor* NewOwner, APawn* NewInstigator, bool bCanPlaySound)
{
	// 装备武器：设置持有者和发起者，吸附到指定插槽，关闭物品碰撞和特效
	SetOwner(NewOwner);
	SetInstigator(NewInstigator); 

	AttachMeshToSocket(Inparent, InSocketName);
	ItemState = EItemState::EIS_Equipped; 	 
	playHitSound(bCanPlaySound);
	DisableCollision();
	DeactivateEffects();
}

void AWeapon::DeactivateEffects()
{
	// 停用武器Niagara粒子特效
	if (NiagaraEffect)
	{
		NiagaraEffect->Deactivate();
	}
}

void AWeapon::DisableCollision()
{
	// 关闭物品拾取球体的碰撞检测
	if (SphereComponent)
	{
		SphereComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}

void AWeapon::playHitSound(bool bCanPlaySound)
{
	// 播放装备音效
	if (EquipSound && bCanPlaySound == true)
	{
		UGameplayStatics::PlaySoundAtLocation(this, EquipSound, GetActorLocation());
	}
}

void AWeapon::AttachMeshToSocket(USceneComponent* Inparent, const FName& InSocketName)
{
	// 将武器网格体吸附到指定骨骼插槽
	FAttachmentTransformRules TransformRules(EAttachmentRule::SnapToTarget, true);
	ItemMesh->AttachToComponent(Inparent, TransformRules, InSocketName);
}

// 武器盒体碰撞回调：攻击动画期间盒体启用 Overlap 后触发
// 流程：排除友军 → BoxTrace 精确检测 → ApplyDamage 造成伤害 → ExecuteGetHit 受击响应 → CreatFields 创建立场
void AWeapon::OnBoxOverlap(UPrimitiveComponent* OverlappedComponnent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// 跳过同阵营目标
	if (ActotIsSameType(OtherActor)) return;

	FHitResult BoxHit;
	BoxTrace(BoxHit);
	if (BoxHit.GetActor())
	{
		if(ActotIsSameType(BoxHit.GetActor())) return;
		// 造成 UE 标准伤害，触发 TakeDamage 回调
		UGameplayStatics::ApplyDamage(BoxHit.GetActor(),Damage,GetInstigator()->GetController(),this,UDamageType::StaticClass());
		ExecuteGetHit(BoxHit);// 调用 IHitInterface 受击接口
		CreatFields(BoxHit.ImpactPoint);// 蓝图实现：在命中点创建立场，驱动 Chaos 破碎
	}
}

bool AWeapon::ActotIsSameType(AActor* OtherActor)
{
	// 判断攻击者和被攻击者是否同属敌人阵营，防止友军伤害
	return GetOwner()->ActorHasTag(TEXT("Enemy")) && OtherActor->ActorHasTag(TEXT("Enemy"));
}

void AWeapon::ExecuteGetHit(FHitResult& BoxHit)
{
	// 对命中目标调用IHitInterface受击接口
	IHitInterface* HitInterface = Cast<IHitInterface>(BoxHit.GetActor());
	if (HitInterface)
	{
		//HitInterface->GetHit(BoxHit.ImpactPoint);
		HitInterface->Execute_GetHit(BoxHit.GetActor(), BoxHit.ImpactPoint, GetOwner());
	}
}

// 盒体射线检测：从武器起止位置扫过一个盒体，精确判断命中的目标
// IgnoreActors 列表防止同一帧内重复命中同一对象，碰撞通道使用自定义 TraceTypeQuery1
void AWeapon::BoxTrace(FHitResult& BoxHit)
{
	const FVector Start = BoxTraceStart->GetComponentLocation();
	const FVector End = BoxTraceEnd->GetComponentLocation();
	// 构建忽略列表：自身 + 持有者 + 已命中目标
	TArray<AActor*> ActorsToIngore;
	ActorsToIngore.Add(this);
	if(GetOwner()) ActorsToIngore.AddUnique(GetOwner());

	for (AActor* Actor : IgnoreActors)
	{
		ActorsToIngore.AddUnique(Actor);
	}

	UKismetSystemLibrary::BoxTraceSingle(
		this,
		Start,
		End,
		BoxTraceExtent,
		BoxTraceStart->GetComponentRotation(),
		ETraceTypeQuery::TraceTypeQuery1,// 自定义碰撞通道
		false,
		ActorsToIngore,
		bShowBoxDebug ? EDrawDebugTrace::ForDuration : EDrawDebugTrace::None,
		BoxHit,
		true
	);
	IgnoreActors.AddUnique(BoxHit.GetActor());// 将命中目标加入忽略列表，防止同一帧重复命中
}

