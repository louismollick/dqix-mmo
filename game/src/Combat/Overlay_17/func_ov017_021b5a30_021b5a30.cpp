#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "GameState/GameState.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

extern "C" void func_ov017_0218d5c8(unsigned char* arg0);
extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);
extern "C" void EnablePlayerControl_020397c0(void* object);
extern "C" int GetFollowCamera_020100f8(char* gameState);
extern "C" void EnableCameraFollow_020a2794(void* camera);

extern int gMainHeap_02114e20;

struct Struct_ov017_021b5a30 {
	char unknown_0_[0x40];
	SafeAllocator spriteAllocator_40_;
	unsigned char isMiniMedal_54_;
	char unknown_55_[0x58 - 0x55];
	SafeAllocator effectAllocator_58_;
};

// USA: EndPotOrBarrelLoot_ov017_021b5a30
extern "C" ARM void EndPotOrBarrelLoot_ov017_021b5a30(struct Struct_ov017_021b5a30* task) {
	int gameResources = ((int)GetGameResources());
	if (task->isMiniMedal_54_ != 0 && gameResources != 0) {
		func_ov017_0218d5c8((unsigned char*)gameResources);
		task->isMiniMedal_54_ = 0;
	}

	void* spriteBufferStart = task->spriteAllocator_40_.GetSignedAllocator();
	if (spriteBufferStart != NULL) {
		task->spriteAllocator_40_.Destroy();
		func_02012da4((AllocatorUnion*)&gMainHeap_02114e20, spriteBufferStart);
	}

	void* effectBufferStart = task->effectAllocator_58_.GetSignedAllocator();
	if (effectBufferStart != NULL) {
		task->effectAllocator_58_.Destroy();
		func_02012da4((AllocatorUnion*)&gMainHeap_02114e20, effectBufferStart);
	}

	GameState* gameState = GameState::GetInstance();
	GameObject* currentLeader = gameState->GetUnknownGameObject();
	if (currentLeader != NULL) {
		EnablePlayerControl_020397c0(currentLeader);
	}

	int followCamera = GetFollowCamera_020100f8((char*)gameState);
	if (followCamera != 0) {
		EnableCameraFollow_020a2794((void*)followCamera);
	}

	if (gameResources != 0) {
		ClearFlags04((GameResources*)gameResources, 0x80);
	}
}
