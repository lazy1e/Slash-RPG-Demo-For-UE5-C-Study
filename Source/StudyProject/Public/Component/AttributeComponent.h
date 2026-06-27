#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AttributeComponent.generated.h"

// 属性组件：统一管理角色的血量、金币、灵魂等数值，提供增减和查询接口
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class STUDYPROJECT_API UAttributeComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UAttributeComponent();
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	void RegenStamina(float DeltaTime);
protected:
	virtual void BeginPlay() override;

private:
	// 当前血量与最大血量
	UPROPERTY(EditAnywhere,Category = "Actor Attributes")
	float Health;
	UPROPERTY(EditAnywhere, Category = "Actor Attributes")
	float MaxHealth;
	// 当前精力与最大精力
	UPROPERTY(EditAnywhere, Category = "Actor Attributes")
	float Stamina;
	UPROPERTY(EditAnywhere, Category = "Actor Attributes")
	float MaxStamina;
	// 金币数量
	UPROPERTY(EditAnywhere, Category = "Actor Attributes")
	int32 Gold;
	// 灵魂数量
	UPROPERTY(EditAnywhere, Category = "Actor Attributes")
	int32 Souls;
	UPROPERTY(EditAnywhere, Category = "Actor Attributes")
	float DodgeCost = 14.f;
	UPROPERTY(EditAnywhere, Category = "Actor Attributes")
	float StaminaRegeneRate = 8.f;
		
public:
	void ReceiveDamage(float Damage);
	void UseStamina(float StaminaCost);
	float GetHealthPercent();
	float GetStaminaPercent();
	bool isAlive();

	void AddSouls(int32 NumberOfSouls);
	void AddGold(int32 AmountOfGold);

	FORCEINLINE int32 GetGold() const { return Gold; }
	FORCEINLINE int32 GetSouls() const { return Souls; }
	FORCEINLINE float GetDodgeCost() const { return DodgeCost; }
	FORCEINLINE float GetStamina() const { return Stamina; }
};
