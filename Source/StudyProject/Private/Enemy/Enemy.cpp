#include "Enemy/Enemy.h"
#include "Navigation/PathFollowingComponent.h"
#include "Perception/PawnSensingComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Component/AttributeComponent.h"
#include "Components/WidgetComponent.h"
#include "HUD/HealthBarComponent.h"
#include "Animation/AnimInstance.h"
#include "AIController.h"
#include "Item/Weapons/Weapon.h"
#include "Item/Soul.h"


// 敌人构造：初始化 PawnSensing（视距4000，视角45°半角）和头顶血条组件
// 关闭控制器旋转，使用角色朝向旋转
AEnemy::AEnemy()
{
	PrimaryActorTick.bCanEverTick = true;

    GetMesh()->SetCollisionObjectType(ECollisionChannel::ECC_WorldDynamic);
	GetMesh()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Visibility,ECollisionResponse::ECR_Block);
	GetMesh()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera, ECollisionResponse::ECR_Ignore);
	GetMesh()->SetGenerateOverlapEvents(true);

	HealthBarWidget = CreateDefaultSubobject<UHealthBarComponent>(TEXT("HealthBar"));
	HealthBarWidget->SetupAttachment(GetRootComponent());

	GetCharacterMovement()->bOrientRotationToMovement = true;
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	PawnSensing = CreateDefaultSubobject<UPawnSensingComponent>(TEXT("PawnSensing"));
	PawnSensing->SightRadius = 4000.f;
	PawnSensing->SetPeripheralVisionAngle(45.f);
}

// BeginPlay：缓存 AI 控制器引用，绑定视觉感知回调，初始化巡逻状态并打上 Enemy 标签
void AEnemy::BeginPlay()
{
	Super::BeginPlay();
	EnemyController = Cast<AAIController>(GetController());
	if (PawnSensing)PawnSensing->OnSeePawn.AddDynamic(this, &AEnemy::PawnSeen); 
	InitializeEnemy();

	Tags.Add(FName("Enemy"));
}

// 死亡后停止AI逻辑；处于战斗状态时检查战斗目标，否则检查巡逻目标
void AEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if(IsDead()) return;
	if(EnemyState > EEnemyState::EES_Patrolling) CheckCombatTarget(); 
	else CheckPatrolTarget();
}

// 从WeaponClass生成武器并自动装备到敌人右手插槽
void AEnemy::SpawnDefaultWeapon()
{
	UWorld* World = GetWorld();
	if (World && WeaponClass)
	{
		AWeapon* DefaultWeapon = World->SpawnActor<AWeapon>(WeaponClass);
		DefaultWeapon->Equip(GetMesh(), FName("RightHandSocket"), this, this, false);
		EquippedWeapon = DefaultWeapon;

	}
}

// 初始化敌人：隐藏血条 → 移向巡逻点 → 生成默认武器
void AEnemy::InitializeEnemy()
{
	HideHealthBar();
	MoveToTarget(PatrolTarget);
	SpawnDefaultWeapon();
}

// 死亡处理：设为 Dead 状态，清除攻击定时器，禁用碰撞和血条，设置延迟销毁，生成灵魂掉落
void AEnemy::Die()
{
	Super::Die();

	EnemyState = EEnemyState::EES_Dead;
	ClearAttackTimer();//清除攻击定时器
	DisableCapsule();//关闭碰撞
	HideHealthBar();//隐藏血条
	SetLifeSpan(DeathLifeSpan);//设置死后生命周期
	GetCharacterMovement()->bOrientRotationToMovement = false;//锁定旋转
	SetWeaponCollisionEnable(ECollisionEnabled::NoCollision);//关闭碰撞
	SpawnSoul();//生成灵魂
}

// 生成灵魂掉落物：在敌人位置生成 Soul Actor，并将敌人当前灵魂值设置到掉落物上
void AEnemy::SpawnSoul()
{
	UWorld* World = GetWorld();
	if (World && SoulClass && Attributes)
	{
		ASoul* SpawnSoul = World->SpawnActor<ASoul>(SoulClass, GetActorLocation(), GetActorRotation());
		if(SpawnSoul) SpawnSoul->SetSouls(Attributes->GetSouls());

	}
}

// 巡逻等待结束，继续向巡逻目标移动
void AEnemy::PatrolTimerFinished()
{
	MoveToTarget(PatrolTarget);
}

// 判断目标是否在指定半径范围内
bool AEnemy::InTargetRange(AActor* Target, double Radius)
{
	if(Target == nullptr) return false;
	const double DistanceToTarget = (Target->GetActorLocation() - GetActorLocation()).Size();
	return DistanceToTarget <= Radius;
}
// 通过AI控制器向目标发起寻路移动，接受半径50
void AEnemy::MoveToTarget(AActor* Target)
{
	if (EnemyController == nullptr || Target == nullptr) return;
	FAIMoveRequest MoveRequest;
	MoveRequest.SetGoalActor(Target);
	MoveRequest.SetAcceptanceRadius(50.f);
	EnemyController->MoveTo(MoveRequest);

}
// 随机选择巡逻点：从 PatrolTargets 数组中排除当前目标后随机选取
TObjectPtr<AActor> AEnemy::ChoosePatrolTarget()
{
	TArray<AActor*> ValidTargets;
	for (auto Target : PatrolTargets)
	{
		if (Target != PatrolTarget)            // 排除当前巡逻点
		{
			ValidTargets.AddUnique(Target);
		}
	}
	const int32 NumPatrolTargets = ValidTargets.Num();
	if (NumPatrolTargets > 0)
	{
		const int32 TargetSelection = FMath::RandRange(0, NumPatrolTargets - 1);
		return ValidTargets[TargetSelection];
	}

	return nullptr;
}

// 敌人攻击：设为交战中状态，播放攻击蒙太奇
void AEnemy::Attack()
{
	Super::Attack();
	if (CombatTarget == nullptr) return;
	EnemyState = EEnemyState::EES_Engaged;
	PlayAttackMontage();
}


// 攻击条件：在攻击半径内 且 非攻击/交战/死亡状态
bool AEnemy::CanAttack()
{
	bool bCanAttack =
		IsInsideAttackRadius() && 
		!IsAttacking() &&
		!IsEngaged() &&
		!IsDead();
	return bCanAttack;
}

// 受伤后同步更新头顶血条显示
void AEnemy::HandleDamage(float DamageAmount)
{
	Super::HandleDamage(DamageAmount);

	if (Attributes && HealthBarWidget)
	{
		HealthBarWidget->SetHealthPercent(Attributes->GetHealthPercent());
	}
}

// 攻击动画结束：回到NoState，重新评估战斗目标
void AEnemy::AttackEnd()
{
	EnemyState = EEnemyState::EES_NoState;
	CheckCombatTarget();	
}

// 视觉感知回调：检测到带有 EngageableTarget 标签的 Pawn 时，锁定为战斗目标并开始追击
// 检测到 Dead 标签则清除战斗目标
void AEnemy::PawnSeen(APawn* SeenPawn)
{
	const bool bShouldChaseTarget =
	EnemyState != EEnemyState::EES_Dead &&
	EnemyState != EEnemyState::EES_Chasing &&
	EnemyState < EEnemyState::EES_Attacking &&
	SeenPawn->ActorHasTag(FName("EngageableTarget"));

	if (bShouldChaseTarget)
	{
		CombatTarget = SeenPawn;
		ClearPatrolTimer();
		ChaseTarget();
	}
	if (SeenPawn->ActorHasTag(FName("Dead"))) CombatTarget = nullptr;
}

// 巡逻目标到达检查：到达巡逻点后随机选择下一个目标，等待随机时间后继续巡逻
void AEnemy::CheckPatrolTarget()
{
	if (InTargetRange(PatrolTarget, PatrolRadius))
	{
		PatrolTarget = ChoosePatrolTarget();
		const float WaitTime = FMath::RandRange(WaitTimeMin, WaitTimeMax);
		GetWorldTimerManager().SetTimer(PatrolTimer, this, &AEnemy::PatrolTimerFinished, WaitTime);
	}
}

// 战斗目标检查：根据与玩家的距离分三层决策
// 超出 CombatRadius(1000) → 失去兴趣，回到巡逻
// 在战斗半径但超出 AttackRadius(150) → 追击玩家
// 进入 AttackRadius → 启动攻击定时器
void AEnemy::CheckCombatTarget()
{
	// 第1层：超出战斗半径 → 清除攻击，丢掉目标，回巡逻
	if (IsOutsideCombatRadius())
	{
		ClearAttackTimer();
		LoseInterest();
		if (!IsEngaged()) StartPatrolling();
	}
	// 第2层：在战斗半径内但超出攻击半径 → 清除攻击，继续追击
	else if (IsOutsideAttackRadius() && !IsChasing())
	{
		ClearAttackTimer();
		if (!IsEngaged()) ChaseTarget();
	}
	// 第3层：进入攻击半径内 → 开始攻击
	else if (CanAttack()) StartAttackTimer(); 
}

// 受击响应：显示血条，清除巡逻和攻击定时器，关闭武器碰撞，停止攻击动画
void AEnemy::GetHit_Implementation(const FVector& ImpactPoint, AActor* Hitter)
{
	Super::GetHit_Implementation(ImpactPoint,Hitter);

	if (!IsDead()) ShowHealthBar();
	ClearPatrolTimer();
	ClearAttackTimer();
	SetWeaponCollisionEnable(ECollisionEnabled::NoCollision);

	StopAttackMontage();


}

// 受到伤害时锁定攻击者为战斗目标，根据距离决定追击或攻击
float AEnemy::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	HandleDamage(DamageAmount); 
	CombatTarget = EventInstigator->GetPawn();
	if (IsInsideAttackRadius())
	{
		EnemyState = EEnemyState::EES_Attacking;
	}
	else if (IsOutsideAttackRadius())
	{
		ChaseTarget(); 
	}
	return DamageAmount;
}

// Actor销毁前清理持有的武器
void AEnemy::Destroyed()
{
	if (EquippedWeapon)
	{
		EquippedWeapon->Destroy(); 
	}
}

// 隐藏头顶血条
void AEnemy::HideHealthBar()
{
	if (HealthBarWidget)
	{
		HealthBarWidget->SetVisibility(false);
	}
}

// 显示头顶血条
void AEnemy::ShowHealthBar()
{
	if (HealthBarWidget)
	{
		HealthBarWidget->SetVisibility(true);
	}
}

// 失去对玩家的兴趣：清除战斗目标并隐藏血条
void AEnemy::LoseInterest()
{
	CombatTarget = nullptr;
	HideHealthBar();
}

// 开始巡逻：设 Patrolling 状态，减速为巡逻速度（125），通过 AI 控制器移向巡逻目标
void AEnemy::StartPatrolling()
{
	EnemyState = EEnemyState::EES_Patrolling;
	GetCharacterMovement()->MaxWalkSpeed = PatrollingSpeed;
	MoveToTarget(PatrolTarget);
}

// 追击目标：设 Chasing 状态，加速为追击速度（300），移向战斗目标
void AEnemy::ChaseTarget()
{
	EnemyState = EEnemyState::EES_Chasing;
	GetCharacterMovement()->MaxWalkSpeed = ChasingSpeed;
	MoveToTarget(CombatTarget);
}

// 目标是否超出战斗半径(1000)
bool AEnemy::IsOutsideCombatRadius()
{
	return !InTargetRange(CombatTarget, CombatRadius);
}

// 目标是否超出攻击半径(150)
bool AEnemy::IsOutsideAttackRadius()
{
	return !InTargetRange(CombatTarget, AttackRadius);
}

// 目标是否在攻击半径内(150)
bool AEnemy::IsInsideAttackRadius()
{
	return InTargetRange(CombatTarget, AttackRadius);
};

// 是否处于追击状态
bool AEnemy::IsChasing()
{
	return EnemyState == EEnemyState::EES_Chasing;
}

// 是否处于攻击状态
bool AEnemy::IsAttacking()
{
	return EnemyState == EEnemyState::EES_Attacking;
}

// 是否处于死亡状态
bool AEnemy::IsDead()
{
	return EnemyState == EEnemyState::EES_Dead;
}

// 是否处于交战中状态
bool AEnemy::IsEngaged()
{
	return EnemyState == EEnemyState::EES_Engaged;
}

// 清除巡逻等待定时器
void AEnemy::ClearPatrolTimer()
{
	GetWorldTimerManager().ClearTimer(PatrolTimer);
}

// 启动攻击定时器：设 Attacking 状态，在随机时间间隔（0.5s~1s）后触发 Attack()
void AEnemy::StartAttackTimer()
{
	EnemyState = EEnemyState::EES_Attacking;
	const float AttackTime = FMath::RandRange(AttackMin, AttackMax);
	GetWorldTimerManager().SetTimer(AttackTimer, this, &AEnemy::Attack, AttackTime);
}

// 清除攻击间隔定时器
void AEnemy::ClearAttackTimer()
{
	GetWorldTimerManager().ClearTimer(AttackTimer);
}





