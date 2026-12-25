#include <globaldefs.h>
#include "Resource/MessageSystem.h"
#include "Resource/MessageUpdate.h"

extern "C" void StopSoundEffect_0205eabc(void*, void*, int);
extern int gSoundEffectManager_02108760;
extern int data_02107820;

// USA: func_02045688
ARM void MessageWindow_02021b84::func_02045688() {
    if (unknown_19b3_ && hasTextSound_19b2_) {
        StopSoundEffect_0205eabc(&gSoundEffectManager_02108760, &data_02107820, 0);
        unknown_19b3_ = 0;
    }
}
