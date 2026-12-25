#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"


struct Struct_ov014_021845ec {
	char unknown_0_[0x16];
	short step_16_;
	int loadTaskId_18_;
	int pAllocator_1c_;
};

// USA: ResetMonsterHauntsLoad_ov014_02188d10
extern "C" ARM int ResetMonsterHauntsLoad_ov014_02188d10(struct Struct_ov014_021845ec* monsterHaunts) {
	int backgroundLoader = (int)BackgroundLoader::GetInstance();
	if (monsterHaunts->loadTaskId_18_ >= 0) {
		((BackgroundLoader*)(backgroundLoader))->RemoveTask((int)(monsterHaunts->loadTaskId_18_));
		monsterHaunts->loadTaskId_18_ = -1;
	}
	monsterHaunts->step_16_ = 0;
	monsterHaunts->pAllocator_1c_ = 0;
	return 1;
}
