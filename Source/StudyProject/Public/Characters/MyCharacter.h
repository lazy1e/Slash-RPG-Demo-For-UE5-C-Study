
#pragma once

#include "CoreMinimal.h"
#include "BaseCharacter.h"
#include "CharacterTypes.h"
#include "Interface/PickUpInterface.h"
#include "MyCharacter.generated.h"


class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
class UGroomComponent; 
class AItem;
class UAnimMontage;
class UEchoOverlay;
class ASoul;
class ATreasure;


UCLASS()
class STUDYPROJECT_API AMyCharacter : public ABaseCharacter,public IPickUpInterface
{
	GENERATED_BODY()

public:
	AMyCharacter();
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;
	void SetHUDHealth();
	virtual void GetHit_Implementation(const FVector& ImpactPoint, AActor* Hitter) override;
	virtual void SetOverlappingItem(AItem* Item) override;
	virtual void AddSouls(ASoul* Soul) override;
	virtual void AddGold(ATreasure* Treasure) override;
protected:
	virtual void BeginPlay() override;

	void InitializeEchoOverlay();

	UFUNCTION(BlueprintCallable)
	void AttachWeaponToBack();

	UFUNCTION(BlueprintCallable)
	void AttachWeaponToHand();

	UFUNCTION(BlueprintCallable)
	void FinshEquipping();

	UFUNCTION(BlueprintCallable)	
	void HitReactionEnd();

	UFUNCTION()
	virtual bool CanAttack() override;
	virtual void AttackEnd() override;
	virtual void DodgeEnd() override;

	bool CanDisarm();
	bool CanArm();

	virtual void Die() override;
	void OnDeathComplete();

public:	
	UFUNCTION()
	void EquipWeapon();

	virtual void Attack() override;
	void Dodge();
	bool HasEnoughStamina();
	bool IsOccupied();
	void PlayEquipMontage(const FName& SectionName);

	FORCEINLINE AItem* GetOverlappingItem() const { return OverlappingItem; }//getter

	FORCEINLINE void SetCharacterState(ECharacterState State) { CharacterState = State; }
	FORCEINLINE ECharacterState GetCharacterState() const { return CharacterState; }

	FORCEINLINE void SetActionState(EActionState State) { ActionState = State; }
	FORCEINLINE EActionState GetActionState() const { return ActionState; }

private:
	UPROPERTY(VisibleAnywhere, Category = "CameraArm")
	TObjectPtr<USpringArmComponent> CameraArm;

	UPROPERTY(VisibleAnywhere, Category = "Camera")
	TObjectPtr<UCameraComponent> ViewCamera;

	UPROPERTY(VisibleAnywhere, Category = "Half")
	TObjectPtr<UGroomComponent> Hair;

	UPROPERTY(VisibleAnywhere, Category = "Hair")
	TObjectPtr<UGroomComponent> Eyebrows;

	UPROPERTY(VisibleInstanceOnly)
	TObjectPtr<AItem> OverlappingItem;

	UPROPERTY(EditAnywhere, Category = "Montage")
	TObjectPtr<UAnimMontage> EquipMontage;

	UPROPERTY(BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	ECharacterState CharacterState = ECharacterState::ECS_Unequipped;

	UPROPERTY(BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	EActionState ActionState = EActionState::EAS_Unoccupied;

	UPROPERTY()
	TObjectPtr<UEchoOverlay> EchoOverlay;


};
