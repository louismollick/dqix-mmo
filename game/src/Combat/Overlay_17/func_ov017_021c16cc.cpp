#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Resource/GameResources.h"

int IsBrightnessTransitionActive(GameResources*);
void SetBrightness(GameResources*, int, int);
extern "C" void ReloadFieldObjects_ov017_021a2fa0(void* gameResources);

struct Struct_ov017_021c16cc {
    unsigned char unknown_0_[0x1];
    unsigned char isFinished_1_;
    unsigned char unknown_2_[0x6];
    signed char step_8_;
    unsigned char unknown_9_;
};

// USA: UpdateFieldObjectReloadTask_ov017_021c16cc
extern "C" ARM void UpdateFieldObjectReloadTask_ov017_021c16cc(Struct_ov017_021c16cc* task) {
#if defined(jpn)
 enum {Enum_ov017_021c16cc_1844=0x524};
#else
 enum {Enum_ov017_021c16cc_1844=0x734};
#endif
    GameResources* gameResources = GetGameResources();
    int loader = (int)BackgroundLoader::GetInstance();
    signed char step = task->step_8_;
    if (step == 0) {
        SetBrightness(gameResources, -0x10, 0xf);
        task->step_8_ = task->step_8_ + 1;
        return;
    }
    if (step != 1) {
        return;
    }
    if (IsBrightnessTransitionActive(gameResources) != 0) {
        return;
    }
    if (((BackgroundLoader*)((void*)loader))->GetNumQueuedTasks() > 0) {
        return;
    }
    ReloadFieldObjects_ov017_021a2fa0(gameResources);
    void* eventTask = *(void**)((char*)gameResources + 0x3000 + Enum_ov017_021c16cc_1844);
    if (((unsigned char*)eventTask)[2] == 0) {
        SetBrightness(gameResources, 0, 0xf);
    }
    if (task->unknown_9_ != 0) {
        SetBrightness(gameResources, -0x10, 0);
    }
    task->isFinished_1_ = 1;
}
