#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "EchoHUD.generated.h"

class UEchoOverlay;

/**
 * 
 */
UCLASS()
class STUDYPROJECT_API AEchoHUD : public AHUD
{
	GENERATED_BODY()
	
public:

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(EditDefaultsOnly,Category = "Echo")
	TSubclassOf<UEchoOverlay> EchoOverlayClass;

	UPROPERTY()
	TObjectPtr<UEchoOverlay> EchoOverlay;

public:
	FORCEINLINE UEchoOverlay* GetEchoOverlay() const { return EchoOverlay; }
};
