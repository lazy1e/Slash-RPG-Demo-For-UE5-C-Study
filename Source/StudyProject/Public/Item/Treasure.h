#pragma once

#include "CoreMinimal.h"
#include "Item/Item.h"
#include "Treasure.generated.h"

class USoundBase;

/**
 * 
 */
UCLASS()
class STUDYPROJECT_API ATreasure : public AItem
{
	GENERATED_BODY()
	
protected:

	virtual void OnSphereOverlapBegin(UPrimitiveComponent* OverlappedComponnent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) override;

private:
	UPROPERTY(EditAnywhere,Category = "Treasure Properties")
	int32 Gold;

public:
	FORCEINLINE int32 GetGold() const { return Gold; }
};
