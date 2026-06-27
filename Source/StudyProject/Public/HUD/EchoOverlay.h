#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "EchoOverlay.generated.h"

class UProgressBar;
class UTextBlock;
/**
 * 
 */
UCLASS()
class STUDYPROJECT_API UEchoOverlay : public UUserWidget
{
	GENERATED_BODY()
	
public:

	void SetHealthBarPercent(float Percent);
	void SetStaminaBarPercent(float Percent);
	void SetGold(int32 Gold);
	void SetSoul(int32 Soul);


private:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> EchoHealthBar;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> EchoStaminaBar;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> GoldCount;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> SoulCount;

};
