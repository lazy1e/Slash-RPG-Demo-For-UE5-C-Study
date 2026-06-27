
#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "HitInterface.generated.h"

UINTERFACE(MinimalAPI)
class UHitInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 受击接口 - 统一处理所有能被武器击中的 Actor 的受击响应
 * 实现了此接口的类包括：ABaseCharacter（玩家/敌人）、ABreakableActor（可破碎物）
 */
class STUDYPROJECT_API IHitInterface
{
	GENERATED_BODY()

public:
	// 蓝图中可实现的受击事件，ImpactPoint 为命中点，Hitter 为攻击者
	UFUNCTION(BlueprintNativeEvent)
	void GetHit(const FVector& ImpactPoint, AActor* Hitter);
};
