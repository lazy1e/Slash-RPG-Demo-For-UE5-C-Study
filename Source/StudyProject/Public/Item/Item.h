#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Item.generated.h"


class USphereComponent;
class UNiagaraComponent;
class UNiagaraSystem;

enum class EItemState : uint8
{
	EIS_Hovering UMETA(DisplayName = "Hovering"),//悬停
	EIS_Equipped UMETA(DisplayName = "Equipped"),//装备
};


UCLASS()
class STUDYPROJECT_API AItem : public AActor
{
	GENERATED_BODY()
	
public:	
	AItem();

protected:
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintPure, Category = "Math")
	float TransformSin();
	UFUNCTION(BlueprintPure, Category = "Math")
	float TransformCosin();
	//模板函数
	template<typename T>
	T AVG(T a, T b);

	UFUNCTION(BlueprintCallable)
	virtual void OnSphereOverlapBegin(UPrimitiveComponent* OverlappedComponnent,AActor* OtherActor,UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION(BlueprintCallable)
	virtual void OnSphereEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	
	virtual void SpawnPickupSystem();
	virtual void SpawnPickupSound();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> ItemMesh;

	EItemState ItemState = EItemState::EIS_Hovering;


	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon")
	TObjectPtr<USphereComponent> SphereComponent;

	UPROPERTY(EditAnywhere)
	TObjectPtr<UNiagaraComponent> NiagaraEffect;

	UPROPERTY(EditAnywhere)
	TObjectPtr<UNiagaraSystem> PickupEffect;

	UPROPERTY(EditAnywhere)
	TObjectPtr<USoundBase> PickupSound;
public:	
	virtual void Tick(float DeltaTime) override;
private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	float RunningTime;
	//用于三角函数
	UPROPERTY(EditAnywhere,BlueprintReadWrite, category = "sine Parameters", meta = (AllowPrivateAccess = "true"))
	float Amplitude = 0.5f;//振幅
	UPROPERTY(EditAnywhere, BlueprintReadWrite, category = "sine Parameters", meta = (AllowPrivateAccess = "true"))
	float TimeConstant = 5.f;//时间常数 






};

template<typename T>
inline T AItem::AVG(T a, T b)
{
	return (a + b) / 2;
}
