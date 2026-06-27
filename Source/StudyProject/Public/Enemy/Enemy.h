
#pragma once

#include "CoreMinimal.h"
#include "Characters/BaseCharacter.h"
#include "Characters/CharacterTypes.h"
#include "Enemy.generated.h"

class USoundBase;
class UParticleSystem;
class UHealthBarComponent;
class AAIController;
class UPawnSensingComponent;
class AWeapon;

UCLASS()
class STUDYPROJECT_API AEnemy : public ABaseCharacter
{
	GENERATED_BODY()

public:
	AEnemy();

	/*<AActor>*/
	virtual void Tick(float DeltaTime) override;
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;
	virtual void Destroyed() override;

	/*<IHitInterface>*/
	virtual void GetHit_Implementation(const FVector& ImpactPoint, AActor* Hitter) override;


protected:
	/*<AActor>*/
	virtual void BeginPlay() override;
	/*<ABaseCharacter>*/
	virtual void Die() override;
	void SpawnSoul();
	virtual void Attack() override;
	virtual bool CanAttack() override;
	virtual void HandleDamage(float DamageAmount) override;

	UPROPERTY(BlueprintReadOnly)
	EEnemyState EnemyState = EEnemyState::EES_Patrolling;

private:
	/* AI Behavior */
	void CheckPatrolTarget();
	void CheckCombatTarget();
	void PatrolTimerFinished();
	void HideHealthBar();
	void ShowHealthBar();
	void LoseInterest();
	void StartPatrolling();
	void ChaseTarget();
	bool IsOutsideCombatRadius();
	bool IsOutsideAttackRadius();
	bool IsInsideAttackRadius();
	bool IsChasing();
	bool IsAttacking();
	bool IsDead();
	bool IsEngaged();
	void ClearPatrolTimer();
	void StartAttackTimer();
	void ClearAttackTimer();
	bool InTargetRange(AActor* Target, double Radius);
	void MoveToTarget(AActor* Target);
	TObjectPtr<AActor> ChoosePatrolTarget();
	virtual void AttackEnd() override;
	void SpawnDefaultWeapon();
	void InitializeEnemy();


	UFUNCTION()
	void PawnSeen(APawn* SeenPawn);

	UPROPERTY(VisibleAnywhere, Category = "HUD")
	TObjectPtr<UHealthBarComponent> HealthBarWidget;

	UPROPERTY(visibleAnywhere, Category = "AI Navigation")
	TObjectPtr<UPawnSensingComponent> PawnSensing;

	UPROPERTY(EditAnywhere)
	TSubclassOf<AWeapon> WeaponClass;



	UPROPERTY(EditAnywhere)
	double CombatRadius = 1000.f;//Õ½¶·°ë¾¶

	UPROPERTY(EditAnywhere)
	double AttackRadius = 150.f;//¹¥»÷°ë¾¶

	UPROPERTY(EditAnywhere)
	double PatrolRadius = 200.f;//Ñ²Âßµã°ë¾¶

	UPROPERTY()
	TObjectPtr<AAIController> EnemyController;
	//current patrol target
	UPROPERTY(EditAnywhere, Category = "AI Navigation")
	TObjectPtr<AActor> PatrolTarget;//Ñ²Âßµã

	UPROPERTY(EditAnywhere, Category = "AI Navigation")
	TArray<AActor*> PatrolTargets;//Ñ²ÂßµãÊý×é

	FTimerHandle PatrolTimer;//¼ÆÊ±Æ÷
	UPROPERTY(EditAnywhere, Category = "AI Navigation")
	double WaitTimeMin = 5.f;
	UPROPERTY(EditAnywhere, Category = "AI Navigation")
	double WaitTimeMax = 10.f;

	UPROPERTY(EditAnywhere, category = "Combat")
	float PatrollingSpeed = 125.f;

	FTimerHandle AttackTimer;
	UPROPERTY(EditAnywhere, Category = "Combat")
	float AttackMin = 0.5f;

	UPROPERTY(EditAnywhere, Category = "Combat")
	float AttackMax = 1.f;

	UPROPERTY(EditAnywhere, category = "Combat")
	float ChasingSpeed = 300.f;

	UPROPERTY(EditAnywhere, Category = "Combat")
	float DeathLifeSpan = 8.f;

	UPROPERTY(EditAnywhere, Category = "Combat")
	TSubclassOf<class ASoul> SoulClass;

};
