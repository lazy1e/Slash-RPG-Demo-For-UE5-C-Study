#include "Component/AttributeComponent.h"

UAttributeComponent::UAttributeComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

}


void UAttributeComponent::BeginPlay()
{
	Super::BeginPlay();

}

void UAttributeComponent::ReceiveDamage(float Damage)
{
	// 扣血并限制在[0, MaxHealth]范围内
	Health = FMath::Clamp(Health - Damage, 0.0f, MaxHealth);
}

void UAttributeComponent::UseStamina(float StaminaCost)
{
	// 消耗体力并限制在[0, MaxStamina]范围内
	Stamina = FMath::Clamp(Stamina - StaminaCost, 0.0f, MaxStamina);
}

float UAttributeComponent::GetHealthPercent()
{
	// 返回血量百分比(0.0~1.0)
	return Health / MaxHealth;
}

float UAttributeComponent::GetStaminaPercent()
{
	// 返回体力百分比(0.0~1.0)
	return Stamina / MaxStamina;
}

bool UAttributeComponent::isAlive()
{
	// 判断是否存活(血量>0)
	return Health > 0.f;
}

void UAttributeComponent::AddSouls(int32 NumberOfSouls)
{
	// 累加灵魂值
	Souls += NumberOfSouls;
}

void UAttributeComponent::AddGold(int32 AmountOfGold)
{
	// 累加金币值
	Gold += AmountOfGold;
}


void UAttributeComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

}

void UAttributeComponent::RegenStamina(float DeltaTime)
{
	// 按速率随时间自动回复体力（速率×DeltaTime）
	Stamina = FMath::Clamp(Stamina + StaminaRegeneRate * DeltaTime, 0.0f, MaxStamina);
}

