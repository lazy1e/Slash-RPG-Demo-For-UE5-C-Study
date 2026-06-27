

#include "Characters/MyAnimInstance.h"
#include "Characters/MyCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"

void UMyAnimInstance::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
	// 缓存角色引用和CharacterMovementComponent指针
	MyCharacter = Cast<AMyCharacter>(TryGetPawnOwner());
	if (MyCharacter)
	{
		MyCharacterMovement = MyCharacter->GetCharacterMovement();
	}
}

void UMyAnimInstance::NativeUpdateAnimation(float DeltaTime)
{
	Super::NativeUpdateAnimation(DeltaTime);
	// 每帧更新：水平速度(动画混合)、下落状态、装备状态
	if (MyCharacterMovement)
	{
		// 计算水平面速度大小，用于 Idle/Run/Jump 动画混合
		GroundSpeed = UKismetMathLibrary::VSizeXY(MyCharacterMovement->Velocity);
		IsFalling = MyCharacterMovement->IsFalling(); 
		// 同步装备状态，用于切换空手/持武器动画姿态
		CharacterState = MyCharacter->GetCharacterState();
		ActionSate = MyCharacter->GetActionState();
		DeathPose = MyCharacter->GetDeathPose();
	}
}
