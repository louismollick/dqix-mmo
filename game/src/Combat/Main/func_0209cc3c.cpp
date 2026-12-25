#include <globaldefs.h>
#include "Graphics/LightingManager.h"

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

extern "C" ARM void* func_0205ec34(void);
extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);

struct Struct_0209cc3c {
    unsigned int zoneId_0_0_ : 16;
    unsigned int musicIndex_2_0_ : 6;
    unsigned int flagIndex_2_6_ : 9;
    unsigned int isNightOnly_3_7_ : 1;
};

struct Struct_0209cc3c_2 { struct Struct_0209cc3c* pEntries_0_; unsigned char count_4_; };
struct Struct_0209cc3c_3 { char unknown_0_[0x98]; int timeOfDayIndex_98_; };

// USA: FindZoneMusicOverride_0209cc3c
extern "C" ARM int FindZoneMusicOverride_0209cc3c(struct Struct_0209cc3c_2* overrides, unsigned short zoneId) {
    void* flagManager = func_0205ec34();
    struct Struct_0209cc3c_3* lightingManager = (struct Struct_0209cc3c_3*)LightingManager::GetInstance();
    int i;
    for (i = 0; i < overrides->count_4_; i++) {
        struct Struct_0209cc3c* override = &overrides->pEntries_0_[i];
        if (override->zoneId_0_0_ != zoneId) continue;
        if (!func_0206dfb0((int)flagManager, (unsigned char*)flagManager + 0x8c, override->flagIndex_2_6_)) continue;
        if (!override->isNightOnly_3_7_ || lightingManager->timeOfDayIndex_98_ == 0) return override->musicIndex_2_0_;
    }
    return -1;
}
