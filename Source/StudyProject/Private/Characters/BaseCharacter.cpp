#include "Characters/BaseCharacter.h"
#include "Item/Weapons/Weapon.h"
#include "Components/BoxComponent.h"
#include "Component/AttributeComponent.h"
#include <Kismet/GameplayStatics.h>
#include "Components/CapsuleComponent.h"




ABaseCharacter::ABaseCharacter()
{
	// 战斗基类构造：创建属性组件，胶囊体忽略摄像机碰撞
	PrimaryActorTick.bCanEverTick = true;

	Attributes = CreateDefaultSubobject<UAttributeComponent>(TEXT("Attributes"));

	GetCapsuleComponent()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera, ECollisionResponse::ECR_Ignore);
}

void ABaseCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

// 统一受击入口：存活时根据攻击方向播放受击动画和音效/粒子，否则触发死亡
void ABaseCharacter::GetHit_Implementation(const FVector& ImpactPoint ,AActor* Hitter)
{
	if (IsAlive() && Hitter) DirectionalHitReact(Hitter->GetActorLocation());
	else Die();
	PlayHitSound(ImpactPoint);
	SpawnHitParticles(ImpactPoint);
}

void ABaseCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}
void ABaseCharacter::Attack() 
{
	// 攻击前检查：战斗目标已死亡则清除引用
	if (CombatTarget && CombatTarget->ActorHasTag(FName("Dead")))
	{
		CombatTarget = nullptr;
	}
}
void ABaseCharacter::Die() 
{
	// 死亡处理：标记Dead标签，播放随机死亡动画
	Tags.Add(FName("Dead"));
	PlayDeathMontage();
}
bool ABaseCharacter::CanAttack() { return false; }
bool ABaseCharacter::IsAlive() { return Attributes && Attributes->isAlive(); }
void ABaseCharacter::AttackEnd() {}

void ABaseCharacter::DodgeEnd()
{
}


void ABaseCharacter::SetWeaponCollisionEnable(ECollisionEnabled::Type CollisionEnabled)
{
	// 开关武器的攻击盒体碰撞并清空忽略列表
	if (EquippedWeapon && EquippedWeapon->GetWeaponBox())
	{
		EquippedWeapon->GetWeaponBox()->SetCollisionEnabled(CollisionEnabled);
		EquippedWeapon->IgnoreActors.Empty();
	}
}
void ABaseCharacter::PlayHitReactMontage(const FName& SectionName)
{
	// 播放受击反应蒙太奇的指定方向段落
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();

	if (AnimInstance && HitReactMontage)
	{
		AnimInstance->Montage_Play(HitReactMontage);
		AnimInstance->Montage_JumpToSection(SectionName, HitReactMontage);
	}
}
// 方向受击判定：计算攻击方向与角色前向的夹角，通过点积和叉积确定角度和方向
// 分为四个方向：Front（±45°）、Left（-135°~-45°）、Right（45°~135°）、Back（其余）
void ABaseCharacter::DirectionalHitReact(const FVector& ImpactPoint)
{
	const FVector Forward = GetActorForwardVector();                          // 角色前向
	const FVector ImpactLowered(ImpactPoint.X, ImpactPoint.Y, GetActorLocation().Z);
	const FVector ToHit = (ImpactLowered - GetActorLocation()).GetSafeNormal(); // 攻击来源方向

	const double CosTheta = FVector::DotProduct(Forward, ToHit);             // 点积求夹角余弦
	double Theta = FMath::Acos(CosTheta);                                    // 反余弦得弧度角
	Theta = FMath::RadiansToDegrees(Theta);                                  // 转为角度

	const FVector CrossProduct = FVector::CrossProduct(Forward, ToHit);      // 叉积判定左右（Z值正负）
	if (CrossProduct.Z < 0)
	{
		Theta *= -1.f; // Z为负说明在左侧，角度取负
	}

	FName Section("Back");

	if (Theta >= -45.f && Theta < 45.f)
	{
		Section = FName("Front");
	}
	else if (Theta >= -135.f && Theta < -45.f)
	{
		Section = FName("Left");
	}
	else if (Theta >= 45.f && Theta < 135.f)
	{
		Section = FName("Right");
	}
	PlayHitReactMontage(Section);
}

void ABaseCharacter::PlayHitSound(const FVector& ImpactPoint)
{
	// 在命中点播放受击音效
	if (HitSound) UGameplayStatics::PlaySoundAtLocation(this, HitSound, ImpactPoint);
}

void ABaseCharacter::SpawnHitParticles(const FVector& ImpactPoint)
{
	// 在命中点生成受击粒子特效
	if (HitParticles) UGameplayStatics::SpawnEmitterAtLocation(this, HitParticles, ImpactPoint);

}

void ABaseCharacter::HandleDamage(float DamageAmount)
{
	// 扣血处理（委托给AttributeComponent）
	if (Attributes) Attributes->ReceiveDamage(DamageAmount);
}

void ABaseCharacter::PlayMontageSection(UAnimMontage* Montage, const FName& SectionName)
{
	// 播放蒙太奇动画的指定段落
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	if (AnimInstance && Montage)
	{
		AnimInstance->Montage_Play(Montage);
		AnimInstance->Montage_JumpToSection(SectionName, Montage);
	}
}
int32 ABaseCharacter::PlayRandomMontageSection(UAnimMontage* Montage, const TArray<FName>& SectionNames)
{
	// 从多个段落名中随机选取一个播放
	if (SectionNames.Num() <= 0) return -1;
	const int32 MaxSectionIndex = SectionNames.Num() - 1;
	const int32 Selection = FMath::RandRange(0, MaxSectionIndex);
	PlayMontageSection(Montage, SectionNames[Selection]);

	return Selection;
}
int32 ABaseCharacter::PlayAttackMontage()
{
	return PlayRandomMontageSection(AttackMontage, AttackMontageSections);
}

int32 ABaseCharacter::PlayDeathMontage()
{
	// 随机播放死亡蒙太奇的某个段落并记录死亡姿势索引
	const int32 Selection = PlayRandomMontageSection(DeathMontage, DeathMontageSections);
	TEnumAsByte<EDeathPose> Pose(Selection);
	if (Pose < EDeathPose::EDP_MAX) DeathPose = Pose;

	return Selection;
}

void ABaseCharacter::StopAttackMontage()
{
	// 停止攻击蒙太奇动画，0.25秒淡出
	UAnimInstance* AnimInstace = GetMesh()->GetAnimInstance();
	if (AnimInstace) AnimInstace->Montage_Stop(0.25f,AttackMontage);
}

void ABaseCharacter::PlayDodgeMontage()
{
	// 播放闪避蒙太奇的Dodge段落
	PlayMontageSection(DodgeMontage, FName("Dodge"));
}

FVector ABaseCharacter::GetTranslationWarpTarget()
{
	// 计算位移扭曲目标：距离战斗目标WarpTargetDistance的位置
	if (CombatTarget == nullptr) return FVector();

	const FVector CombatTargetLocation = CombatTarget->GetActorLocation();
	const FVector Location = GetActorLocation();

	FVector TargetToAttacker = (Location - CombatTargetLocation).GetSafeNormal(); // 归一化方向向量
	TargetToAttacker *= WarpTargetDistance; // 缩放到指定距离

	return CombatTargetLocation + TargetToAttacker; // 返回目标位置
}

FVector ABaseCharacter::GetRotationWarpTarget()
{
	// 返回战斗目标位置，用于攻击时朝向扭曲
	if (CombatTarget)
	{
		return CombatTarget->GetActorLocation();  // 返回战斗目标的位置
	}
	return FVector();
}

void ABaseCharacter::DisableCapsule()
{
	// 禁用胶囊体碰撞（死亡/倒地时使用）
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}
