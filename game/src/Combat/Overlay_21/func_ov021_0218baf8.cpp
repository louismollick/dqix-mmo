#if defined(jpn)
#define R(j,u) (j)
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"

extern "C" int func_ov009_02184a18(int arg0);
extern "C" void PlayPendingSound_0203aa08(void* manager);
extern "C" void UpdateSound_020bbd9c(void);
extern int gSoundEffectManager_02108760;

struct Struct_ov021_0218b5fc_2 {
    unsigned char unknown_0_[0x40];
    int pCreationMenu_40_;
    unsigned char unknown_44_[0xb8 - 0x44];
    int isFinished_b8_;
};

// USA: UpdateHeroCreationScene_ov021_0218baf8
extern "C" ARM void UpdateHeroCreationScene_ov021_0218baf8(struct Struct_ov021_0218b5fc_2* scene) {
    BackgroundLoader::GetInstance()->RemoveAllLocks();
    if (func_ov009_02184a18(scene->pCreationMenu_40_) != 0) {
        scene->isFinished_b8_ = 1;
    }
    PlayPendingSound_0203aa08(&gSoundEffectManager_02108760);
    UpdateSound_020bbd9c();
}
