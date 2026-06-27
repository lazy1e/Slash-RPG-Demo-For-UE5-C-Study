# Slash RPG Demo - UE5 C++ 第三人称动作战斗

基于 Unreal Engine 5 的第三人称动作战斗 Demo，使用 C++ 和蓝图混合开发。玩家可装备武器攻击可破碎物体与 AI 敌人，体验完整的战斗交互循环。

## 功能特性

- **角色系统** — WASD 移动、鼠标视角、空格跳跃、Shift 闪避，EnhancedInput 驱动
- **武器装备** — E 键装备/卸下武器，AnimMontage 动画混合
- **战斗系统** — 鼠标左键攻击，BoxTrace 射线检测命中，FieldSystem 力场击碎可破坏物
- **可破碎物体** — GeometryCollection 混沌破碎，破碎后生成掉落物
- **AI 敌人** — PawnSensing 感知 + AIController 导航，巡逻/追击/攻击三层状态机
- **掉落拾取** — Treasure（金币）和 Soul（灵魂）两种掉落，自动拾取更新 HUD
- **体力系统** — 闪避消耗体力，未占用时自动回复
- **主菜单** — 开始游戏 / 退出，死亡后自动返回菜单

## 技术栈

| 类别 | 技术 |
|------|------|
| 引擎 | Unreal Engine 5.7 |
| 语言 | C++17 + Blueprint |
| 输入 | Enhanced Input System |
| 动画 | Animation Blueprint + Anim Montage |
| 物理 | Chaos Destruction + Field System |
| AI | Behavior Tree 替代方案（PawnSensing + AIController） |
| UI | UMG (Unreal Motion Graphics) |

## 项目结构

```
Source/StudyProject/
├── Public/
│   ├── Characters/          # 角色：BaseCharacter, MyCharacter, Enemy, CharacterTypes
│   ├── BreakableActor/      # 可破碎物体
│   ├── Component/           # AttributeComponent 属性组件
│   ├── Enemy/               # 敌人 AI
│   ├── Game/                # GameMode
│   ├── HUD/                 # EchoOverlay, HealthBar, EchoHUD
│   ├── Interface/           # HitInterface, PickUpInterface
│   ├── Item/                # Item 基类, Treasure, Soul, Weapon
│   ├── Pawns/               # Bird 装饰
│   └── PlayerController/    # MyPlayerController
└── Private/                 # 对应实现文件
```

## 操作说明

| 按键 | 功能 |
|------|------|
| W/A/S/D | 移动 |
| 鼠标 | 视角旋转 |
| 空格 | 跳跃 |
| 左 Shift | 闪避 |
| E | 装备/卸下武器 |
| 鼠标左键 | 攻击 |

## 构建运行

1. 克隆仓库
2. 右键 `StudyProject.uproject` → Generate Visual Studio project files
3. 打开 `StudyProject.sln`，用 Development Editor 配置编译
4. 启动 `StudyProject.uproject`

> 需要安装 UE5.7 并配置 C++ 编译环境（Visual Studio 2022）。

## 开发日志

- EnhancedInput 输入映射
- Axe 武器碰撞盒 + Chaos Field System 破碎
- GeometryCollection 可破坏物 + 掉落生成
- PickUpInterface 接口（金币/灵魂拾取）
- PawnSensing 敌人 AI（巡逻→追击→攻击）
- 闪避体力消耗/回复闭环
- UMG 主菜单 + 死亡返回

## 许可

MIT License
