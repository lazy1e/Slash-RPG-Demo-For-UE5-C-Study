#pragma once

#include "CoreMinimal.h"
#include "Item/Item.h"
#include "Soul.generated.h"

class UNiagaraSystem;

/**
 * 
 */
UCLASS()
class STUDYPROJECT_API ASoul : public AItem
{
	GENERATED_BODY()
	
public:

protected:
	virtual void OnSphereOverlapBegin(UPrimitiveComponent* OverlappedComponnent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) override;

private:
	UPROPERTY(EditAnywhere, Category = "Soul Properties")
	int32 Souls;

public:
	FORCEINLINE int32 GetSouls() const { return Souls; }
	FORCEINLINE void SetSouls(int32 NumbeOfSouls) { Souls = NumbeOfSouls; }
};
