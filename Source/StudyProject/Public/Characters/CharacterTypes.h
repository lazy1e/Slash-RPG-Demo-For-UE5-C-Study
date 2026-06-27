#pragma once

// 角色装备状态枚举 - 控制武器是否在手中、双手还是单手
UENUM(BlueprintType)
enum class ECharacterState : uint8
{
	ECS_Unequipped UMETA(DisplayName = "Unequipped"),                     // 未装备武器，空手状态
	ECS_EquippedOneHandedWeapon UMETA(DisplayName = "Equipped OneHanded Weapon"),  // 装备单手武器
	ECS_EquippedTwoHandedWeapon UMETA(DisplayName = "Equipped TwoHanded Weapon")   // 装备双手武器（预留）
};

// 角色动作状态枚举 - 决定当前能否接收玩家输入，实现动作互斥
UENUM(BlueprintType)
enum class EActionState : uint8
{
	EAS_Unoccupied UMETA(DisplayName = "Unoccupied"),   // 空闲状态，可接收移动/攻击/装备输入
	EAS_Attacking UMETA(DisplayName = "Attacking"),     // 攻击中，锁定移动和装备操作
	EAS_Equipping UMETA(DisplayName = "Equipping"),     // 装备/卸下武器动画播放中
	EAS_HitReaction UMETA(DisplayName = "HitReaction"), // 受击硬直中，无法操作
	EAS_Dead UMETA(DisplayName = "Dead"),               // 死亡状态，锁定所有输入
	EAS_Dodge UMETA(DisplayName = "Dodge"),             // 死亡状态，锁定所有输入

};

// 死亡姿势枚举 - 用于随机选择不同的死亡动画
UENUM(BlueprintType)
enum EDeathPose
{
	EDP_Death1 UMETA(DisplayName = "Death1"),
	EDP_Death2 UMETA(DisplayName = "Death2"),
	EDP_Death3 UMETA(DisplayName = "Death3"),
	EDP_Death4 UMETA(DisplayName = "Death4"),
	EDP_Death5 UMETA(DisplayName = "Death5"),
	EDP_Death6 UMETA(DisplayName = "Death6"),

	EDP_MAX UMETA(DisplayName = "DefaultMax")   // 最大值，用于随机范围上限
};

// 敌人 AI 状态枚举 - 驱动敌人巡逻/追击/攻击/死亡的行为状态机
UENUM(BlueprintType)
enum class EEnemyState : uint8
{
	EES_NoState UMETA(DisplayName = "NoState"),
	EES_Dead UMETA(DisplayName = "Dead"),             // 死亡：禁用 AI，播放死亡动画
	EES_Patrolling UMETA(DisplayName = "Patrolling"), // 巡逻：在 TargetPoint 间移动，低速
	EES_Chasing UMETA(DisplayName = "Chasing"),       // 追击：发现玩家后加速追赶
	EES_Attacking UMETA(DisplayName = "Attacking"),   // 攻击：进入攻击范围，定时发动攻击
	EES_Engaged UMETA(DisplayName = "Engaged")        // 交战中：攻击动画播放中
};
