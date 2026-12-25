#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "Memory/SafeAllocator.h"

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

extern "C" void* GetZone3D_02012fe4(void);
struct ActiveZone_020fdd44;
extern "C" struct ActiveZone_020fdd44* GetActiveZones_02027ca4(void);
struct ActiveZone_02028bac {
	unsigned short unknown_0_;
	unsigned short unknown_2_;
	unsigned char unknown_4_[0xc];
	SafeAllocator* pMonsterAllocator_10_;
#if defined(jpn)
	unsigned char unknown_14_[0x2f4];
#else
	unsigned char unknown1_14_[0x2f8];
#endif
	unsigned char monsterBattleDataOverrides_30c_[0xc];
};
extern "C" struct ActiveZone_02028bac* GetActiveZoneByIndex_02028bac(struct ActiveZone_02028bac* zones, int index);
struct ActiveZone_020288e0;
extern "C" void ResetActiveZone_020289c4(struct ActiveZone_020288e0* activeZone);
extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" void ClearMonsterBattleDataOverrides_020a8e88(void* overrides);
extern "C" void ClearGameObjectByIndex_0200fd48(GameState* gameState, int index);
struct Struct_020a8e9c_3;
extern "C" void func_020a8e9c(Struct_020a8e9c_3*, SafeAllocator*, void*, unsigned int);

extern AllocatorUnion gMainHeap_02114e20;
extern const char gMonsterBattleDataOverridesPath_ov017_021d7638[];
#pragma opt_propagation off

// USA: SetUpSingleActiveZone_ov017_0219fda0
extern "C" ARM void SetUpSingleActiveZone_ov017_0219fda0(void) {
	GameState* gameState = GameState::GetInstance();
	GetZone3D_02012fe4();
	struct ActiveZone_020fdd44* activeZones = GetActiveZones_02027ca4();
	for (int i = 0; i < 4; i++) {
		struct ActiveZone_02028bac* activeZone = GetActiveZoneByIndex_02028bac((struct ActiveZone_02028bac*)activeZones, i);
		ResetActiveZone_020289c4((struct ActiveZone_020288e0*)activeZone);
		void* previousHeapBlock = (void*)activeZone->pMonsterAllocator_10_->GetSignedAllocator();
		if (previousHeapBlock) {
			activeZone->pMonsterAllocator_10_->Destroy();
			func_02012da4(&gMainHeap_02114e20, previousHeapBlock);
		}
	}
	for (int objectIndex = 0x70; objectIndex <= 0x9f; objectIndex++) {
		ClearGameObjectByIndex_0200fd48(gameState, objectIndex);
	}
	struct ActiveZone_02028bac* firstActiveZone = GetActiveZoneByIndex_02028bac((struct ActiveZone_02028bac*)activeZones, 0);
	unsigned int heapSize = 0xa000;
	firstActiveZone->unknown_2_ |= 4;
	firstActiveZone->unknown_0_ = 3;
	void* heapBlock = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, heapSize);
	firstActiveZone->pMonsterAllocator_10_->CreateTypeA(heapBlock, heapSize);
	if (firstActiveZone == NULL) return;
	ClearMonsterBattleDataOverrides_020a8e88(firstActiveZone->monsterBattleDataOverrides_30c_);
	BackgroundLoader::AddLockGlobal();
	unsigned int fileSize;
	if (LoadFileIntoMemory(gMonsterBattleDataOverridesPath_ov017_021d7638, g_fileScratchSpace, &fileSize) != NULL) {
		func_020a8e9c((Struct_020a8e9c_3*)firstActiveZone->monsterBattleDataOverrides_30c_, firstActiveZone->pMonsterAllocator_10_, g_fileScratchSpace, fileSize);
	}
	BackgroundLoader::RemoveLockGlobal();
}
