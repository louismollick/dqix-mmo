#include <globaldefs.h>
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_020a87d0_2;
extern char gSoundEffectManager_02108760;
extern "C" void UnloadExtraSoundSet_0205eb80(void* manager);
extern "C" void LoadExtraSoundSet_0205eb54(void* manager, int soundSetToLoad, int soundSet);
extern "C" void PlayExtraSoundEffect_0205eb90(void* manager, int soundEffectIndex, int handle);
extern "C" void* func_0202ae18(void);
struct LocalWireless_0202c1a4;
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(struct LocalWireless_0202c1a4* wireless);
extern "C" void SendZoneFeatureOccupancy_ov017_021d1874(unsigned char featureKind, unsigned char bmdjId, unsigned char entryId, int occupancyChange, int playerIndex, int isInstant, int arg6);

struct Struct_020a87d0 {
    unsigned char unknown_0_;
    unsigned char unknown_1_;
    unsigned char unknown_2_;
    unsigned char unknown_3_;
    unsigned char unknown_4_;
    unsigned char unknown_5_;
};

// USA: func_020a87d0
extern "C" ARM void func_020a87d0(struct Struct_020a87d0* arg0) {
    if (arg0->unknown_4_ == 1) return;
    arg0->unknown_4_ = 1;

    struct Struct_020a87d0_2* var0 = (struct Struct_020a87d0_2*)GetGameResources();
    if (IsBrightnessWithinValidRange((GameResources*)var0, false) != 0) {
        UnloadExtraSoundSet_0205eb80(&gSoundEffectManager_02108760);
        LoadExtraSoundSet_0205eb54(&gSoundEffectManager_02108760, 0x72, 0x72);
        PlayExtraSoundEffect_0205eb90(&gSoundEffectManager_02108760, 0, 0);
    }

    signed char var1 = GetOwnProtagonistObjectIndex_0202c1a4((struct LocalWireless_0202c1a4*)func_0202ae18());
    arg0->unknown_5_ |= (1 << var1);
    SendZoneFeatureOccupancy_ov017_021d1874(arg0->unknown_0_, arg0->unknown_1_, arg0->unknown_2_, 1, var1 & 0xff, 0, 0);
}
