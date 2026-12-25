#include <globaldefs.h>
#include "Resource/MessageSystem.h"

struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);

extern int gSoundEffectManager_02108760;
extern int data_02107820;

// USA: func_020455f8
ARM void MessageWindow_02021b84::func_020455f8() {
    if (unknown_19b3_ == 1 || hasTextSound_19b2_ == 0) {
        return;
    }
    switch (textSoundType_99c_) {
        case 0:
            PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 0xa, (int)&data_02107820);
            break;
        case 1:
            PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 0xc, (int)&data_02107820);
            break;
        case 2:
            PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 0xb, (int)&data_02107820);
            break;
    }
    unknown_19b3_ = 1;
}
