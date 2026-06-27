#include "Characters/MyCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GroomComponent.h" 
#include "Component/AttributeComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Item/Item.h"
#include "Item/Weapons/Weapon.h"
#include "Animation/AnimInstance.h"
#include "HUD/EchoHUD.h"
#include "HUD/EchoOverlay.h"
#include "Item/Soul.h"
#include "Item/Treasure.h"
#include "Kismet/GameplayStatics.h"



// 玩家角色构造：配置第三人称摄像机、角色移动参数、网格体碰撞预设和Groom毛发组件
AMyCharacter::AMyCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	//相机
	CameraArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraArm"));
	CameraArm->SetupAttachment(GetRootComponent());
	CameraArm->TargetArmLength = 300.f;
	CameraArm->bDoCollisionTest = true;
	ViewCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("ViewCamera"));
	ViewCamera->SetupAttachment(CameraArm);

	//锁定视角
	bUseControllerRotationYaw = false;
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = true; 
	GetCharacterMovement()->RotationRate = FRotator(0.f, 600.f, 0.f);
	GetCharacterMovement()->bConstrainToPlane = true;
	GetCharacterMovement()->bSnapToPlaneAtStart = true;

	//设置胶囊体碰撞预设
	GetMesh()->SetCollisionObjectType(ECollisionChannel::ECC_WorldDynamic);
	GetMesh()->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	GetMesh()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Visibility,ECollisionResponse::ECR_Block);
	GetMesh()->SetCollisionResponseToChannel(ECollisionChannel::ECC_GameTraceChannel1, ECollisionResponse::ECR_Block);
	GetMesh()->SetCollisionResponseToChannel(ECollisionChannel::ECC_WorldDynamic, ECollisionResponse::ECR_Overlap);
	GetMesh()->SetGenerateOverlapEvents(true);


	//头发
	Hair = CreateDefaultSubobject<UGroomComponent>(TEXT("Hair"));
	Hair->SetupAttachment(GetMesh());
	Hair->AttachmentName = FString("Head");
	//眉毛
	Eyebrows = CreateDefaultSubobject<UGroomComponent>(TEXT("Eyebrows"));
	Eyebrows->SetupAttachment(GetMesh());
	Eyebrows->AttachmentName = FString("Head"); 

}

// 初始化玩家Tag（供敌人AI识别）并关联HUD界面
void AMyCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	Tags.Add(FName("EngageableTarget"));

	InitializeEchoOverlay();
}

// 从HUD获取EchoOverlay引用，并初始化血量/体力/金币/灵魂的显示值
void AMyCharacter::InitializeEchoOverlay()
{
	APlayerController* PlayerController = Cast<APlayerController>(GetController());
	if (PlayerController)
	{
		AEchoHUD* EchoHUD = Cast<AEchoHUD>(PlayerController->GetHUD());
		if (EchoHUD)
		{
			EchoOverlay = EchoHUD->GetEchoOverlay();
			if (EchoOverlay && Attributes)
			{
				EchoOverlay->SetHealthBarPercent(Attributes->GetHealthPercent());
				EchoOverlay->SetStaminaBarPercent(1.f);
				EchoOverlay->SetGold(0);
				EchoOverlay->SetSoul(0);
			}
		}
	}
}


void AMyCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// 每帧自动回复体力并刷新HUD体力条
	if (Attributes && EchoOverlay)
	{
		Attributes->RegenStamina(DeltaTime);
		EchoOverlay->SetStaminaBarPercent(Attributes->GetStaminaPercent());
	}
}

// 输入绑定由PlayerController处理，此处留空
void AMyCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

// 处理外部伤害：扣血并刷新HUD血条
float AMyCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	HandleDamage(DamageAmount);
	SetHUDHealth();
	return DamageAmount;
}

// 同步血量百分比到HUD
void AMyCharacter::SetHUDHealth()
{
	if (EchoOverlay && Attributes)
	{
		EchoOverlay->SetHealthBarPercent(Attributes->GetHealthPercent());
	}
}

// 受击响应：关闭武器碰撞，存活时进入受击硬直状态
void AMyCharacter::GetHit_Implementation(const FVector& ImpactPoint, AActor* Hitter)
{
	Super::GetHit_Implementation(ImpactPoint, Hitter);

	SetWeaponCollisionEnable(ECollisionEnabled::NoCollision);
	if (Attributes && Attributes->GetHealthPercent() > 0.f)
	{
		ActionState = EActionState::EAS_HitReaction;
	}
}

void AMyCharacter::SetOverlappingItem(AItem* Item)
{
	OverlappingItem = Item;
}

// 接收灵魂拾取：累加灵魂值到 Attributes 组件，并同步刷新 HUD 显示
void AMyCharacter::AddSouls(ASoul* Soul)
{
	if (Attributes && EchoOverlay)
	{
		Attributes->AddSouls(Soul->GetSouls());
		EchoOverlay->SetSoul(Attributes->GetSouls());
	}
}

// 接收金币拾取：累加金币值到 Attributes 组件，并同步刷新 HUD 显示
void AMyCharacter::AddGold(ATreasure* Treasure)
{
	if (Attributes && EchoOverlay)
	{
		Attributes->AddGold(Treasure->GetGold());
		EchoOverlay->SetGold(Attributes->GetGold());
	}
}

// 攻击条件：空闲状态 且 已装备武器
bool AMyCharacter::CanAttack()
{
	return ActionState == EActionState::EAS_Unoccupied &&
		CharacterState != ECharacterState::ECS_Unequipped;
}
// 卸下武器条件：空闲状态 且 武器在手中
bool AMyCharacter::CanDisarm()
{
	return ActionState == EActionState::EAS_Unoccupied && 
       CharacterState != ECharacterState::ECS_Unequipped;
}
// 装备武器条件：空闲状态 且 未装备 且 拥有武器
bool AMyCharacter::CanArm()
{
	return ActionState == EActionState::EAS_Unoccupied &&
		CharacterState == ECharacterState::ECS_Unequipped &&
		EquippedWeapon;
}
// 武器吸附到背部SpineSocket插槽
void AMyCharacter::AttachWeaponToBack()
{
	if (EquippedWeapon)
	{
		EquippedWeapon->AttachMeshToSocket(GetMesh(), FName("SpineSocket"));
	}
}
// 武器吸附到右手RightHandSocket插槽
void AMyCharacter::AttachWeaponToHand()
{
	if (EquippedWeapon)
	{
		EquippedWeapon->AttachMeshToSocket(GetMesh(), FName("RightHandSocket"));
	}
}
// 装备/卸下动画播放完毕后由AnimNotify调用，恢复空闲状态
void AMyCharacter::FinshEquipping()
{
	ActionState = EActionState::EAS_Unoccupied;
}

// 受击硬直动画结束后由AnimNotify调用，恢复空闲
void AMyCharacter::HitReactionEnd()
{
	ActionState = EActionState::EAS_Unoccupied;
}

// 装备武器：根据当前装备状态三分支处理
// 1. 地上有武器 → 直接拾取装备到右手插槽
// 2. 已装备武器 → 播放卸下动画（UnEquip），武器收回背部
// 3. 未装备但拥有武器 → 播放装备动画（Equip），武器从背部取出
void AMyCharacter::EquipWeapon()
{
	AWeapon* OverlappingWeapon = Cast<AWeapon>(GetOverlappingItem());
	if (OverlappingWeapon)
	{
		OverlappingWeapon->Equip(GetMesh(), FName("RightHandSocket"),this,this);
		SetCharacterState(ECharacterState::ECS_EquippedOneHandedWeapon);
		OverlappingItem = nullptr; //重置重叠物品
		EquippedWeapon = OverlappingWeapon;
	}
	else
	{
		if (CanDisarm())
		{
			PlayEquipMontage(FName("UnEquip"));
			CharacterState = ECharacterState::ECS_Unequipped;
			ActionState = EActionState::EAS_Equipping;
		}
		else if (CanArm())
		{
			PlayEquipMontage(FName("Equip"));
			CharacterState = ECharacterState::ECS_EquippedOneHandedWeapon;
			ActionState = EActionState::EAS_Equipping;
		}
	}
}

// 攻击触发：检查条件后播放攻击蒙太奇动画并进入攻击状态
void AMyCharacter::Attack()
{
	Super::Attack();

	if (CanAttack())
	{
		PlayAttackMontage();
		ActionState = EActionState::EAS_Attacking;
	}
}

void AMyCharacter::Dodge()
{
	// 角色正在执行其他动作 或 体力不足时，不能闪避
	if (IsOccupied() || !HasEnoughStamina()) return;
	PlayDodgeMontage();
	ActionState = EActionState::EAS_Dodge;
	if (Attributes && EchoOverlay)
	{
		Attributes->UseStamina(Attributes->GetDodgeCost());
		EchoOverlay->SetStaminaBarPercent(Attributes->GetStaminaPercent());
	}
}

// 检查当前体力是否大于闪避消耗
bool AMyCharacter::HasEnoughStamina()
{
	return Attributes && Attributes->GetStamina() > Attributes->GetDodgeCost();
}

// 是否正在执行不可中断的动作（攻击/装备/受击等）
bool AMyCharacter::IsOccupied()
{
	return ActionState != EActionState::EAS_Unoccupied;
}

// 攻击动画结束后由AnimNotify调用，恢复空闲
void AMyCharacter::AttackEnd()
{
	ActionState = EActionState::EAS_Unoccupied;
}

// 闪避动画结束后由AnimNotify调用，恢复空闲
void AMyCharacter::DodgeEnd()
{
	ActionState = EActionState::EAS_Unoccupied;
}

// 播放装备/卸下武器蒙太奇动画的指定段落
void AMyCharacter::PlayEquipMontage(const FName& SectionName)
{
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();

	if (AnimInstance && EquipMontage)
	{
		AnimInstance->Montage_Play(EquipMontage);
		AnimInstance->Montage_JumpToSection(SectionName, EquipMontage);
	}
}

// 玩家死亡：设置Dead状态、禁用碰撞，播完死亡动画后返回主菜单
void AMyCharacter::Die()
{
	Super::Die();

	ActionState = EActionState::EAS_Dead;
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// 死亡动画播完后3秒自动返回主菜单
	FTimerHandle DeathTimer;
	GetWorldTimerManager().SetTimer(DeathTimer, this,
		&AMyCharacter::OnDeathComplete,
		DeathMontage->GetPlayLength() + 3.f);
}

void AMyCharacter::OnDeathComplete()
{
	UGameplayStatics::OpenLevel(this, FName("MainMenuMap"));
}


