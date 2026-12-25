#include <globaldefs.h>
#include "Resource/FontBankLoader.h"

#if defined(jpn)
enum { Enum_ov017_021c1404_147456 = 0x22c00, Enum_ov017_021c1404_828 = 0x338, Enum_ov017_021c1404_372 = 0x170 };
#else
enum { Enum_ov017_021c1404_147456 = 0x24000, Enum_ov017_021c1404_828 = 0x33c, Enum_ov017_021c1404_372 = 0x174 };
#endif

#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_020a1df8 func_020a3b70
#endif

extern "C" int GetResources_0200fb8c(int* gameState);
extern "C" int GetFollowCamera_020100f8(char* gameState);
extern "C" void ClearCameraFlags_020a28b0(unsigned char* camera, int flags);
extern "C" void SetCameraFlags_020a28a0(unsigned char* camera, unsigned char flags);
extern "C" void EnablePlayerControl_020397c0(void* object);
extern "C" void func_020a1df8(int arg0);
extern "C" void PushSubOverlay_020a1ef0(int subOverlayEntry);

struct Struct_02018300_3;
extern "C" void DisablePlayerControl_020397cc(struct Struct_02018300_3* object, int standStill);

extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern AllocatorUnion gMainHeap_02114e20;
extern "C" void ReleaseFileTablesForSpace_020a0cc4(unsigned int);
extern "C" void LoadFileTables_020a0c0c(void);

extern "C" void InitAbbeyMenu_ov003_02154720(void* abbeyAddress, unsigned char isVoiceOfVocation);
extern "C" void AllocateAbbeyMenuBuffers_ov003_021544ec(void* abbey, SafeAllocator* allocator);
extern "C" int UpdateAbbeyMenu_ov003_02154af4(void* abbey, unsigned int ticks);
extern "C" void DestroyAbbeyMenu_ov003_021549a8(void* abbey);

extern "C" ARM void SetPartyStatusAppearanceFlags_ov017_021c1264(void);
extern "C" void func_ov017_021c1394(void* arg0);

extern int gAbbeyMenu_ov017_021d8478;

struct Struct_ov017_021c1404 {
	unsigned char unknown_0_;
	unsigned char isFinished_1_;
	char unknown_2_[6];
	SafeAllocator allocator_8_;
	unsigned char step_1c_;
	unsigned char unknown_1d_;
	unsigned char isVoiceOfVocation_1e_;
};

// USA: UpdateAbbeyTask_ov017_021c1404
extern "C" ARM void UpdateAbbeyTask_ov017_021c1404(struct Struct_ov017_021c1404* task) {
	GameState* gameState = GameState::GetInstance();
	int* gameResources = (int*)GetResources_0200fb8c((int*)gameState);
	GameObject* currentLeader = gameState->GetUnknownGameObject();
	int camera = GetFollowCamera_020100f8((char*)gameState);
	SetFlags04((GameResources*)gameResources, 0xc0);
	if (currentLeader) {
		DisablePlayerControl_020397cc((struct Struct_02018300_3*)currentLeader, 1);
	}
	SetCameraFlags_020a28a0((unsigned char*)camera, 3);
	unsigned char step = task->step_1c_;

	if (step == 0) {
		ReleaseFileTablesForSpace_020a0cc4(Enum_ov017_021c1404_147456);
		void* bufferStart = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, Enum_ov017_021c1404_147456);
		if (!bufferStart) {
			LoadFileTables_020a0c0c();
			task->isFinished_1_ = 1;
			return;
		}
		task->allocator_8_.CreateTypeA(bufferStart, Enum_ov017_021c1404_147456);
		task->allocator_8_.Reset();
		void* abbey = task->allocator_8_.Allocate(Enum_ov017_021c1404_828);
		gAbbeyMenu_ov017_021d8478 = (int)abbey;
		if (!abbey) {
			LoadFileTables_020a0c0c();
			task->isFinished_1_ = 1;
			return;
		}
		func_020a1df8(3);
		PushSubOverlay_020a1ef0(1);
		InitAbbeyMenu_ov003_02154720((void*)gAbbeyMenu_ov017_021d8478, task->isVoiceOfVocation_1e_);
		AllocateAbbeyMenuBuffers_ov003_021544ec((void*)gAbbeyMenu_ov017_021d8478, &task->allocator_8_);
		SetPartyStatusAppearanceFlags_ov017_021c1264();
		task->step_1c_ = task->step_1c_ + 1;
		return;
	}
	if (step == 1) {
		unsigned int tickCount = gameState->GetTickCount();
		if (UpdateAbbeyMenu_ov003_02154af4((void*)gAbbeyMenu_ov017_021d8478, tickCount) == 0) return;
		FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
		ClearLoadedFontSets_02094b40(fontLoader);
		CancelFontLoad_02094ab0(fontLoader);
		RequestFontLoad_02094b34(fontLoader, 0x6f, 0x1388, 1, 1);
		task->step_1c_ = task->step_1c_ + 1;
		return;
	}
	if (step == 2) {
		if (!UpdateFontLoad_02094b4c(GetFontLoader_02094a00())) return;
		DestroyAbbeyMenu_ov003_021549a8((void*)gAbbeyMenu_ov017_021d8478);
		task->step_1c_ = task->step_1c_ + 1;
		return;
	}
	if (step != 3) return;

	int* displayControl = (int*)0x4000000;
	unsigned int savedMainScreenLayers = *(unsigned int*)((char*)gAbbeyMenu_ov017_021d8478 + Enum_ov017_021c1404_372);
	*displayControl = (savedMainScreenLayers << 8) | (*displayControl & ~0x1f00);
	ClearFlags04((GameResources*)gameResources, 0xc0);
	EnablePlayerControl_020397c0(currentLeader);
	ClearCameraFlags_020a28b0((unsigned char*)camera, 3);
	func_ov017_021c1394(task);
	LoadFileTables_020a0c0c();
	task->isFinished_1_ = 1;
	SetPartyStatusAppearanceFlags_ov017_021c1264();
}
