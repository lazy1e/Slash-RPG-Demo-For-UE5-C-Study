// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Item/Item.h"
#include "Weapon.generated.h"

class USoundBase;
class UBoxComponent;
class USceneComponent;

/**
 * 
 */
UCLASS()
class STUDYPROJECT_API AWeapon : public AItem
{
	GENERATED_BODY()
	
public:

	AWeapon();

	virtual void Tick(float DeltaTime) override;
	virtual void BeginPlay() override;

public:
	void Equip(USceneComponent* Inparent, FName InSocketName,AActor* NewOwner,APawn* NewInstigator,bool bCanPlaySound = true);

	void DeactivateEffects();

	void DisableCollision();

	void playHitSound(bool bCanPlaySound);

	void AttachMeshToSocket(USceneComponent* Inparent, const FName& InSocketName);

protected:

	UFUNCTION()
	void OnBoxOverlap(UPrimitiveComponent* OverlappedComponnent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	bool ActotIsSameType(AActor* OtherActor);

	void ExecuteGetHit(FHitResult& BoxHit);

private:
	void BoxTrace(FHitResult& BoxHit);

	UPROPERTY(EditAnywhere, category = "Waepon Properties")
	FVector BoxTraceExtent = FVector(5.f);

	UPROPERTY(EditAnywhere, category = "Waepon Properties")
	bool bShowBoxDebug = false;

	UPROPERTY(EditAnywhere,category = "Waepon Properties")
	TObjectPtr<USoundBase> EquipSound;

	UPROPERTY(VisibleAnywhere, category = "Waepon Properties")
	TObjectPtr<UBoxComponent> WeaponBox; 

	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,meta = (AllowPrivateAccess = true) )
	TObjectPtr<USceneComponent> BoxTraceStart;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = true) )
	TObjectPtr<USceneComponent> BoxTraceEnd;

	UPROPERTY(EditAnywhere, category = "Waepon Properties")
	float Damage = 20.f;

public:

	TArray<AActor*> IgnoreActors;

	FORCEINLINE  TObjectPtr<UBoxComponent> GetWeaponBox() const { return WeaponBox; }

	UFUNCTION(BlueprintImplementableEvent)
	void CreatFields(const FVector& FieldLocation);
};
