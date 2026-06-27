#include "Item/Treasure.h"
#include "Characters/MyCharacter.h"
#include "Kismet/GameplayStatics.h"

// 角色拾取金币：调用IPickUpInterface::AddGold，播放音效后销毁
void ATreasure::OnSphereOverlapBegin(UPrimitiveComponent* OverlappedComponnent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	IPickUpInterface* PickupInterface = Cast<IPickUpInterface>(OtherActor);
	if (PickupInterface)
	{
		PickupInterface->AddGold(this);
		SpawnPickupSound();
		Destroy();
	}
}
