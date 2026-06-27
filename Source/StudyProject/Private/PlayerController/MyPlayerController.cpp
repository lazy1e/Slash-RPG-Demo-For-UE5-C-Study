#include "PlayerController/MyPlayerController.h"
#include "EnhancedInputComponent.h"
#include <EnhancedInputSubsystems.h>
#include "GameFramework/Character.h"
#include "Characters/MyCharacter.h"
#include "Characters/MyAnimInstance.h"
#include "Animation/AnimMontage.h"


AMyPlayerController::AMyPlayerController()
{
	// 启用网络复制
	bReplicates = true;
}

void AMyPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// 加载EnhancedInput映射上下文，隐藏鼠标光标
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		if (PlayerContext)	Subsystem->AddMappingContext(PlayerContext, 0);
	}

	bShowMouseCursor = false;
}

// 绑定 EnhancedInput 动作到处理函数，将玩家按键映射到具体游戏行为
void AMyPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(InputComponent);

	if (MoveAction)
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMyPlayerController::Move);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AMyPlayerController::Look);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &AMyPlayerController::Jump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &AMyPlayerController::StopJump);
		EnhancedInputComponent->BindAction(EquipAction, ETriggerEvent::Triggered, this, &AMyPlayerController::EKeyPressed);
		EnhancedInputComponent->BindAction(AttackAction, ETriggerEvent::Triggered, this, &AMyPlayerController::LeftMouseClick);
		EnhancedInputComponent->BindAction(DodgeAction, ETriggerEvent::Triggered, this, &AMyPlayerController::Dodge);
	}
}

// 角色移动：仅在空闲状态下响应输入，将二维输入轴转换为摄像机相对方向的世界空间移动
void AMyPlayerController::Move(const FInputActionValue& Value)
{
	AMyCharacter* EchoCharacter = Cast<AMyCharacter>(GetPawn());
	if(EchoCharacter->GetActionState() != EActionState::EAS_Unoccupied) return;

	const FVector2D InputAxisVector = Value.Get<FVector2D>();
	const FRotator Rotation = GetControlRotation();
	const FRotator YawRotation(0.f, Rotation.Yaw, 0.f);           // 只取 Yaw，保证移动在水平面

	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	if (APawn* ControlledPawn = GetPawn<APawn>())
	{
		ControlledPawn->AddMovementInput(ForwardDirection, InputAxisVector.Y);  // W/S 前后
		ControlledPawn->AddMovementInput(RightDirection, InputAxisVector.X);    // A/D 左右
	}
}

void AMyPlayerController::Look(const FInputActionValue& Value)
{
	// 鼠标视角旋转：水平(Yaw)绕Z轴，垂直(Pitch)俯仰
	const FVector2D LookAxis = Value.Get<FVector2D>();
	AddYawInput(LookAxis.X);
	AddPitchInput(LookAxis.Y);
}

void AMyPlayerController::Jump(const FInputActionValue& Value)
{
	// 空格按下：空闲状态下触发ACharacter内置跳跃
	AMyCharacter* EchoCharacter = Cast<AMyCharacter>(GetPawn());

	if (APawn* ControlledPawn = GetPawn<APawn>())
	{
		if (ACharacter* MyCharacter = Cast<ACharacter>(ControlledPawn))
		{
			if (EchoCharacter->GetActionState() == EActionState::EAS_Unoccupied)
			{
				MyCharacter->Jump();
			}
		}
	}
}

void AMyPlayerController::StopJump(const FInputActionValue& Value)
{
	// 空格释放：停止跳跃上升
	AMyCharacter* EchoCharacter = Cast<AMyCharacter>(GetPawn());
	if (APawn* ControlledPawn = GetPawn<APawn>())
	{
		if (ACharacter* MyCharacter = Cast<ACharacter>(ControlledPawn))
		{
			if (EchoCharacter->GetActionState() == EActionState::EAS_Unoccupied)
			{
				MyCharacter->StopJumping();
			}
		}
	}
}

void AMyPlayerController::EKeyPressed(const FInputActionValue& Value)
{
	// E键：触发角色装备/卸下武器
	if (APawn* ControlledPawn = GetPawn<APawn>())
	{
		if (AMyCharacter* EchoCharacter = Cast<AMyCharacter>(ControlledPawn))
		{
			EchoCharacter->EquipWeapon();
		}
	}
}

void AMyPlayerController::LeftMouseClick(const FInputActionValue& Value)
{
	// 鼠标左键：触发角色攻击
	if (APawn* ControlledPawn = GetPawn<APawn>())
	{
		if (AMyCharacter* EchoCharacter = Cast<AMyCharacter>(ControlledPawn))
		{
			EchoCharacter->Attack();
		}
	}
}

void AMyPlayerController::Dodge(const FInputActionValue& Value)
{
	// 闪避键：触发角色闪避动作
	if (APawn* ControlledPawn = GetPawn<APawn>())
	{
		if (AMyCharacter* EchoCharacter = Cast<AMyCharacter>(ControlledPawn))
		{
			EchoCharacter->Dodge();
		}
	}
}
