#include "Interface/PickUpInterface.h"


// 默认空实现：设置重叠物品，由子类重写
void IPickUpInterface::SetOverlappingItem(AItem* Item)
{
}

// 默认空实现：添加灵魂，由子类重写
void IPickUpInterface::AddSouls(ASoul* Soul)
{
}

// 默认空实现：添加金币，由子类重写
void IPickUpInterface::AddGold(ATreasure* Treasure)
{
}
