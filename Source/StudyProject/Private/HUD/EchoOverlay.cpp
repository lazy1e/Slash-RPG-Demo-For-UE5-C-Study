#include "HUD/EchoOverlay.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"

// 设置血条进度(0.0~1.0)
void UEchoOverlay::SetHealthBarPercent(float Percent)
{
	if (EchoHealthBar)
	{
		EchoHealthBar->SetPercent(Percent);
	}
}

// 设置体力条进度(0.0~1.0)
void UEchoOverlay::SetStaminaBarPercent(float Percent)
{
	if (EchoStaminaBar)
	{
		EchoStaminaBar->SetPercent(Percent);
	}
}

void UEchoOverlay::SetGold(int32 Gold)
{
	if (GoldCount)
	{
		// 格式化为 "X N" 字符串并设置到 TextBlock
		const FString GoldString = FString::Printf(TEXT("X %d"), Gold);
		const FText GoldCountText = FText::FromString(GoldString);
		GoldCount->SetText(GoldCountText);
	}
}

// 格式化灵魂数为'X N'文本并更新显示
void UEchoOverlay::SetSoul(int32 Soul)
{
	if (SoulCount)
	{
		const FString SoulString = FString::Printf(TEXT("X %d"), Soul);
		const FText SoulCountText = FText::FromString(SoulString);
		SoulCount->SetText(SoulCountText);
	}
}
