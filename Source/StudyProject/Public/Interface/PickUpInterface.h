#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "PickUpInterface.generated.h"

UINTERFACE(MinimalAPI)
class UPickUpInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 拾取接口 - 解耦物品（Item/Soul/Treasure）与角色（MyCharacter）的拾取交互
 * 物品通过此接口通知角色拾取事件，角色实现具体的属性累加和 HUD 更新逻辑
 */
class STUDYPROJECT_API IPickUpInterface
{
	GENERATED_BODY()

public:
	virtual void SetOverlappingItem(class AItem* Item);   // 物品进入/离开拾取范围
	virtual void AddSouls(class ASoul* Soul);              // 拾取灵魂
	virtual void AddGold(class ATreasure* Treasure);       // 拾取金币
};
