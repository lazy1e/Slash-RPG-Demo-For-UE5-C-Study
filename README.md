# Slash RPG Demo — UE5 C++ 第三人称动作战斗

<p align="center">
  <img src="https://img.shields.io/badge/Engine-UE%205.7-blue?logo=unrealengine" alt="UE5">
  <img src="https://img.shields.io/badge/Language-C%2B%2B17-%23f34b7d?logo=cplusplus" alt="C++">
  <img src="https://img.shields.io/badge/License-MIT-green" alt="License">
</p>

基于 **Unreal Engine 5.7** 的第三人称动作战斗 Demo，使用 **C++ 与蓝图混合开发**。涵盖角色控制、武器装备、物理破碎、AI 行为、拾取交互、UI 等完整游戏闭环。项目遵循 UE5 最佳实践，展示清晰的分层架构与设计模式应用。

---

## 目录

- [项目演示](#项目演示)
- [功能特性](#功能特性)
- [操作说明](#操作说明)
- [技术架构](#技术架构)
  - [类继承体系](#类继承体系)
  - [接口设计](#接口设计)
  - [状态机设计](#状态机设计)
  - [组件化设计](#组件化设计)
- [核心系统详解](#核心系统详解)
  - [战斗系统](#战斗系统)
  - [AI 系统](#ai-系统)
  - [物理破碎系统](#物理破碎系统)
  - [拾取与属性系统](#拾取与属性系统)
  - [动画系统](#动画系统)
- [设计模式总结](#设计模式总结)
- [Blueprint-C++ 混合策略](#blueprint-c-混合策略)
- [项目结构](#项目结构)
- [构建运行](#构建运行)
- [技术难点与解决](#技术难点与解决)
- [技能展现](#技能展现)
- [许可](#许可)

---

## 项目演示

> 占位：可在此处放置游戏运行截图或 GIF 动图。

---

## 功能特性

### 角色与操控
- **EnhancedInput 输入系统** — W/A/S/D 移动、鼠标视角、Space 跳跃、LeftShift 闪避
- **第三人称摄像机** — SpringArm + CameraComponent，摄像机相对方向移动
- **Animation Blueprint** — GroundSpeed / IsFalling / CharacterState 驱动 Idle → Run → Jump → Equip → Attack 状态混合

### 战斗系统
- **武器装备** — E 键切换装备/卸下，AnimMontage 装备动画混合，武器附着于 Back/Hand 插槽
- **近战攻击** — 鼠标左键攻击，随机播放多种攻击动画，武器碰撞盒在动画通知触发时动态启用/禁用
- **BoxTrace 射线检测** — 多帧持续检测，`IgnoreActors` 数组防止重复命中与自伤
- **受击响应** — 基于命中角度的方向性击退动画 + 受击音效 + 粒子特效

### 物理破碎
- **GeometryCollection 混沌破碎** — 可破坏物体受击后触发物理模拟破碎
- **FieldSystem 力场** — 蓝图实现冲击波效果，武器命中破碎物时创建立场增强视觉反馈

### AI 敌人
- **PawnSensing 视觉感知** — 半视角锥检测玩家，触发状态切换
- **AIController 导航** — NavMesh 路径寻路，MoveToActor 追逐
- **三层状态机** — 巡逻（PatrolTargets 间移动）→ 追击（ChaseTarget 加速）→ 攻击（定时器驱动攻击）
- **战斗距离分层决策** — CombatRadius > AttackRadius 的三层距离判定

### 拾取与属性
- **IPickUpInterface 接口解耦** — 金币（Gold）与灵魂（Soul）通过统一接口拾取
- **UAttributeComponent 组件管理** — Health / Stamina / Gold / Souls 集中存储
- **体力系统** — 闪避消耗 14 点体力，仅在 Unoccupied 状态下自动回复
- **UMG HUD 实时刷新** — 血条、体力条、金币/灵魂计数动态更新

### 游戏流程
- **主菜单** — UMG 控件实现开始游戏 / 退出功能
- **死亡回菜单** — 死亡蒙太奇播放后自动返回主菜单，形成完整游戏循环

---

## 操作说明

| 按键 | 功能 |
|------|------|
| `W / A / S / D` | 前后左右移动 |
| `鼠标` | 视角旋转（Yaw + Pitch） |
| `空格` | 跳跃 |
| `左 Shift` | 闪避（消耗体力） |
| `E` | 装备 / 卸下武器 |
| `鼠标左键` | 攻击 |

---

## 技术架构

### 类继承体系

```
AActor
│
├── AItem ───────────────────────── AWeapon
│     │                                │
│     ├─ SphereComponent (拾取碰撞)    ├─ WeaponBox (攻击碰撞盒)
│     ├─ 悬浮运动 (正弦曲线)            ├─ BoxTrace (射线检测)
│     └─ 拾取音效/粒子                  ├─ IgnoreActors (防自伤)
│                                       ├─ CreatFields (蓝图力场)
│                                       └─ Equip/AttachMeshToSocket
│
├── ACharacter
│     └── ABaseCharacter ◄── IHitInterface
│           │
│           ├─ 受击方向计算 (DirectionalHitReact)
│           ├─ 蒙太奇播放 (攻击/受击/死亡)
│           ├─ 武器碰撞开关 (SetWeaponCollisionEnable)
│           └─ 属性组件 (UAttributeComponent)
│
│           ├── AMyCharacter ◄── IPickUpInterface
│           │     ├─ SpringArm + Camera (第三人称摄像机)
│           │     ├─ EquipWeapon (装备状态机)
│           │     ├─ Dodge + 体力管理
│           │     └─ EchoOverlay (HUD 引用)
│           │
│           └── AEnemy
│                 ├─ UPawnSensingComponent (视觉感知)
│                 ├─ UHealthBarComponent (头顶血条)
│                 ├─ AI 三层状态机
│                 └─ 巡逻/追击/攻击行为
│
├── ABreakableActor ◄── IHitInterface
│     └─ UGeometryCollectionComponent (混沌破碎)
│
└── UActorComponent
      └── UAttributeComponent
            ├─ Health / MaxHealth
            ├─ Stamina / MaxStamina
            ├─ Gold / Souls
            └─ RegenStamina (TickComponent)
```

### 接口设计

| 接口 | 声明方法 | 实现类 | 解耦目标 |
|------|----------|--------|----------|
| `IHitInterface` | `GetHit(ImpactPoint, Hitter)` | `ABaseCharacter`, `ABreakableActor` | 武器命中 → 目标响应，无需知道目标是角色还是物体 |
| `IPickUpInterface` | `SetOverlappingItem` / `AddSouls` / `AddGold` | `AMyCharacter` | 物品重叠通知 → 角色属性更新，Item 不直接依赖 Character |

`IHitInterface` 使用 `BlueprintNativeEvent`，C++ 提供默认实现（方向计算、扣血），蓝图可覆盖追加特效。`IPickUpInterface` 为纯 C++ 虚接口，调用链路完全在代码层。

### 状态机设计

三个正交状态机互不耦合，集中定义在 `CharacterTypes.h`：

| 状态机 | 枚举类型 | 作用域 | 状态 |
|--------|----------|--------|------|
| 装备状态 | `ECharacterState` | 玩家 | Unequipped → EquippedOneHandedWeapon / EquippedTwoHandedWeapon |
| 动作状态 | `EActionState` | 玩家 | Unoccupied → Attacking / Equipping / HitReaction / Dodge / Dead |
| AI 状态 | `EEnemyState` | 敌人 | Patrolling → Chasing → Attacking → Dead |

**关键设计**：`EActionState` 作为"动作互斥锁"——`IsOccupied()` 返回 `ActionState != Unoccupied`，任何非空闲状态下阻止新输入（移动、跳跃、闪避），内部通过 `ActionState == Attacking` 等细粒度判断实现不同互斥规则。

### 组件化设计

```
UAttributeComponent
├─ ReceiveDamage(Damage)          # 扣血 + 死亡判定
├─ UseStamina(StaminaCost)        # 消耗体力
├─ RegenStamina(DeltaTime)        # 每帧自动回复
├─ AddGold/AddSouls()             # 货币累加
├─ GetHealthPercent/GetStaminaPercent()  # 百分比（HUD 用）
└─ isAlive()                      # 存活判断
```

属性数据从角色类剥离为独立 `UActorComponent`，遵循"组合优于继承"原则。玩家和敌人共用同一个组件类，修改属性规则只需改一处。

---

## 核心系统详解

### 战斗系统

**攻击完整链路：**

```
InputAction (鼠标左键)
  → AMyPlayerController::LeftMouseClick
    → AMyCharacter::Attack()
      → ActionState != Unoccupied? 拒绝
      → PlayAttackMontage()          # 随机攻击动画
      → ActionState = Attacking      # 互斥锁定
        → AnimNotify: SetWeaponCollisionEnable(QueryOnly)
          → AWeapon::OnBoxOverlap  # 武器盒碰撞回调
            → 忽略 EquippedWeapon 的 Owner
            → BoxTrace 多帧检测
            → 命中 → ApplyDamage + GetHit + CreatFields
        → AnimNotify: SetWeaponCollisionEnable(NoCollision)
      → AttackEnd()                  # 恢复 Unoccupied
```

**BoxTrace 细节**：使用 `UKismetSystemLibrary::BoxTraceSingle` 在 `GetActorForwardVector` 方向上进行盒体扫描，Start = 武器盒体当前位置，End = Start + ForwardVector * 模长大小的向量。命中过滤：排除 `GetOwner()`、`AcceptableActors` 中的 `AActor*`、以及 `AActor` 中与自身类型相同的 Actor（通过 `ActorIsSameType` 检查）。每次命中后将目标加入 `IgnoreActors`，防止同一帧二次触发。

### AI 系统

**状态转换流程：**

```
    ┌─────────────┐  PawnSeen(玩家)   ┌─────────────┐
    │  Patrolling  │ ───────────────→ │   Chasing    │
    │  巡逻点间移动  │                  │  MoveToActor  │
    └──────┬───────┘                  └──────┬───────┘
           ↑                                 │
           │        Distance > ChaseRadius   │  Distance ≤ AttackRadius
           └─────────────────────────────────┘        │
                                                      ▼
    ┌─────────────┐  HP ≤ 0       ┌─────────────┐
    │    Dead     │ ←───────────── │  Attacking   │
    │ SpawnSoul() │               │ 定时器驱动攻击  │
    └─────────────┘               └──────────────┘
```

**战斗目标检查 `CheckCombatTarget` 三层决策：**

```cpp
void AEnemy::CheckCombatTarget()
{
    if (IsOutsideCombatRadius())              // > 1000cm
        ClearAttackTimer(); LoseInterest();   // 回巡逻
    else if (IsOutsideAttackRadius()          // 150~1000cm
             && !IsChasing())
        ClearAttackTimer(); ChaseTarget();    // 继续追
    else if (CanAttack())                     // ≤ 150cm
        StartAttackTimer();                   // 开始打
}
```

- **巡逻**：在 `PatrolTargets` 数组间逐点 `AIController::MoveTo`，到达后等待 5 秒换下一点
- **追击**：`ChaseTarget` 设置加速度，`MoveToActor(CombatTarget)` 持续追踪，`PawnSensing` 丢失视野后 3 秒 `LoseInterest`
- **攻击**：`StartAttackTimer` 设置定时器，每段攻击动画结束后检查距离决定是否继续

### 物理破碎系统

**ABreakableActor 实现：**

```cpp
ABreakableActor::ABreakableActor()
{
    GeometryCollection = CreateComponent<UGeometryCollectionComponent>();
    GeometryCollection->SetSimulatePhysics(false);  // 初始不模拟
    GeometryCollection->SetCollisionResponseToChannel(
        ECC_GameTraceChannel2, ECollisionResponse::ECR_Block);  // 注册到武器 Trace 通道
}

void ABreakableActor::GetHit_Implementation(const FVector& ImpactPoint, AActor* Hitter)
{
    if (bBroken) return;  // 防重复破碎
    bBroken = true;
    UChaosDestructionListener::AddChaosSolverActorToListen(GetWorld(), this);
    GeometryCollection->SetSimulatePhysics(true);  // 启用物理模拟
    // 生成 Treasure 掉落物
}
```

**AWeapon 命中破碎物时：**
1. `CreatFields(ImpactPoint)` — 蓝图实现，在命中点生成 `BP_FieldSystem` 冲击波，推散碎片
2. `GeometryCollectionComponent` 启用物理模拟 → Chaos 系统接管碎片运动
3. 碎片受重力下落、与地面碰撞，模拟自然破碎效果

### 拾取与属性系统

**拾取完整时序：**

```
AItem::BeginPlay()
  → SphereComponent::OnComponentBeginOverlap 绑定 AItem::OnSphereOverlapBegin

玩家进入碰撞球范围
  → AItem::OnSphereOverlapBegin
    → Cast<IPickUpInterface>(OtherActor)
      → PickUpInterface->SetOverlappingItem(this)  # 角色存储指针
        → AMyCharacter::OverlappingItem = Item

玩家走出范围
  → AItem::OnSphereEndOverlap
    → Cast<IPickUpInterface>(OtherActor)
      → PickUpInterface->SetOverlappingItem(nullptr)  # 清空指针
```

**金币与灵魂拾取：**

```
ASoul::OnSphereOverlapBegin
  → Cast<IPickUpInterface>(OtherActor)
    → PickUpInterface->AddSouls(this)
      → MyCharacter->AddSouls(Soul)
        → Attributes->AddSouls(1)        # 属性累加
        → EchoOverlay->SetSoul(souls)    # HUD 刷新
        → Soul->SpawnPickupSystem()      # 拾取粒子
        → Soul->SpawnPickupSound()       # 拾取音效
        → Soul->Destroy()                # 销毁自身
```

### 动画系统

C++ 层通过 `MyAnimInstance` 向 Animation Blueprint 暴露：
- `GroundSpeed` — 角色速度标量，驱动 Idle / Walk / Run 混合空间
- `IsFalling` — 是否在空中，用于跳跃状态切换
- `CharacterState` — 装备状态，用于 Unequipped / Equipped 动画切换

AnimMontage 通过 C++ `PlayMontageSection` / `PlayRandomMontageSection` 播放，AnimNotify 回调通过 `UFUNCTION(BlueprintCallable)` 桥接回 C++（如 `AttackEnd`、`AttachWeaponToHand`）。

---

## 设计模式总结

| 设计模式 | 应用位置 | 说明 |
|----------|----------|------|
| **接口模式** | `IHitInterface`, `IPickUpInterface` | 解耦武器→目标、物品→角色之间的依赖 |
| **模板方法** | `ABaseCharacter::Attack/Die` | 基类定义流程骨架，子类覆写特定步骤 |
| **状态模式** | `ECharacterState` / `EActionState` / `EEnemyState` | 三层正交状态机管理复杂行为切换 |
| **组件模式** | `UAttributeComponent` | 属性数据与逻辑抽离，组合优于继承 |
| **观察者模式** | `OnComponentBeginOverlap`, `OnPawnSeen` | UE 委托/事件系统实现松耦合通知 |
| **对象池思想** | `IgnoreActors` 数组 | 防止同一帧内重复命中 |
| **策略模式** | `CheckCombatTarget` 距离分层 | 不同距离范围采用不同行为策略 |

---

## Blueprint-C++ 混合策略

| UFUNCTION 说明符 | 示例 | 职责划分 |
|------------------|------|----------|
| `BlueprintNativeEvent` | `GetHit` | C++ 处理核心逻辑（伤害/方向），蓝图可追加特效 |
| `BlueprintImplementableEvent` | `CreatFields` | 纯表现层（力场冲击波），完全蓝图实现 |
| `BlueprintCallable` | `SetWeaponCollisionEnable`、`AttackEnd` | C++ 实现逻辑，AnimNotify 通过蓝图调用 |
| `BlueprintReadOnly` | `CharacterState`、`ActionState` | 状态数据暴露给 Animation Blueprint 驱动动画 |

**原则**：核心逻辑留在 C++（类型安全、性能），表现层开放给蓝图（快速迭代、美术友好）。

---

## 项目结构

```
StudyProject/
├── Source/StudyProject/
│   ├── Public/
│   │   ├── Characters/          # 角色类（BaseCharacter/MyCharacter/CharacterTypes）
│   │   ├── BreakableActor/      # 可破碎物体
│   │   ├── Component/           # AttributeComponent
│   │   ├── Enemy/               # 敌人 AI
│   │   ├── Game/                # GameMode
│   │   ├── HUD/                 # EchoOverlay / HealthBar / EchoHUD
│   │   ├── Interface/           # HitInterface / PickUpInterface
│   │   ├── Item/                # Item / Treasure / Soul / Weapon
│   │   ├── Pawns/               # 装饰用 Bird
│   │   └── PlayerController/    # MyPlayerController
│   └── Private/                 # 对应实现文件（.cpp）
├── Config/                      # DefaultEngine / DefaultInput / DefaultGame
├── Assets/                      # 原始资产（FBX、PNG、WAV）
├── StudyProject.uproject
└── README.md
```

---

## 构建运行

**环境要求：**
- Windows 11
- Unreal Engine 5.7
- Visual Studio 2022（带 C++ 游戏开发工作负载）

**步骤：**
```bash
# 1. 克隆仓库
git clone https://github.com/lazy1e/Slash-RPG-Demo-For-UE5-C-Study.git

# 2. 生成项目文件
# 右键 StudyProject.uproject → Generate Visual Studio project files

# 3. 编译
# 打开 StudyProject.sln → Development Editor → 生成

# 4. 运行
# 启动 StudyProject.uproject
```

> Content 目录未纳入版本管理（资产来自 Epic Marketplace / Mixamo），需自行迁移或重建蓝图资源。

---

## 技术难点与解决

| 难点 | 问题描述 | 解决方案 |
|------|----------|----------|
| **攻击帧精准碰撞** | 攻击动画多帧，需仅在武器挥动帧检测 | AnimNotify 控制碰撞启用/禁用 + IgnoreActors 防重复 |
| **AI 状态转换抖动** | 距离边界附近频繁切换巡逻/追击 | CheckCombatTarget 三层距离阈值 + 定时器防抖 |
| **破碎物体重复触发** | 同一帧内多次 GetHit | `bBroken` 布尔标记，首次破碎后立即返回 |
| **闪避体力门禁错误** | `&&` 写成了 `||`，空闲时体力不够仍可闪避 | 修正为 `IsOccupied \|\| !HasEnoughStamina` 双重门禁 |
| **Soul 拾取不触发** | BeginPlay 中漏调 `Super::BeginPlay()` | 确保子类调用父类初始化，OnComponentBeginOverlap 正确绑定 |
| **打包后菜单无响应** | OpenLevel 的目标关卡未纳入打包列表 | Project Settings → Packaging → Maps to Include |
| **武器碰撞误伤** | 武器碰撞盒碰到自身 | `AWeapon::OnBoxOverlap` 中排除 `GetOwner()` |

---

## 技能展现

本项目展现了以下 **Unreal Engine C++ 开发能力**：

- UE5 Gameplay 框架：GameMode / PlayerController / Character / Actor / Component 完整应用
- EnhancedInput 输入系统三层架构：InputAction → InputMappingContext → C++ 绑定
- C++ 与蓝图混合开发：BlueprintNativeEvent / BlueprintImplementableEvent / BlueprintCallable
- 动画系统集成：Animation Blueprint + AnimMontage + AnimNotify + MotionWarping
- Chaos 物理系统：GeometryCollection 破碎 + FieldSystem 力场
- AI 编程：PawnSensing + AIController + NavMesh 导航 + 多层状态机
- UMG 界面开发：HUD 动态绑定 + 属性百分比实时刷新
- 设计模式：接口隔离、状态模式、组件模式、模板方法、观察者
- 内存管理：UPROPERTY 保护、TObjectPtr 智能指针、GC 友好
- 版本控制：Git + .gitignore 最佳实践

---

## 许可

MIT License — 见 [LICENSE](LICENSE) 文件。
