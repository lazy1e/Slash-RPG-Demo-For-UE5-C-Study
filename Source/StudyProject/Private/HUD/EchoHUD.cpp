#include "HUD/EchoHUD.h"
#include "HUD/EchoOverlay.h"

// 创建EchoOverlay控件并添加到视口
void AEchoHUD::BeginPlay()
{
	Super::BeginPlay();

	UWorld* World = GetWorld();
	if (World)
	{
		APlayerController* Controller = World->GetFirstPlayerController();
		if (Controller && EchoOverlayClass)
		{
			EchoOverlay = CreateWidget<UEchoOverlay>(Controller, EchoOverlayClass);
			EchoOverlay->AddToViewport();
		}
	}


}
