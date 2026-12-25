#include <globaldefs.h>

enum { Enum_0209cd50_10120 = 0x2788, Enum_0209cd50_10118 = 0x2786 };

#include "GameState/GameState.h"



extern "C" void* GetZone3D_02012fe4(void);
extern "C" void* func_02011584(void* arg0);
extern "C" int _s32_div_f(int arg0, int arg1);
struct Struct_02095924_2;
struct Struct_02099950;
extern "C" struct Struct_02099950* func_02099950(struct Struct_02095924_2* arg0, int arg1);
extern "C" int ResolveBaseMusicIndex_0209caf0(int baseMusicIndex);
extern "C" int FindZoneMusicOverride_0209cc3c(void* overrides, int zoneId);

extern int gZoneMusicOverrides_02109be0;

struct Struct_0209cd50 {
    char unknown_0_[0xd];
    unsigned char baseMusicIndex_d_0_ : 7;
    unsigned char : 1;
};

// USA: GetZoneMusicIndex_0209cd50
extern "C" ARM int GetZoneMusicIndex_0209cd50(int zoneId) {
    int musicIndex = 0;
    GameState* gameState = GameState::GetInstance();
    struct Struct_02095924_2* zoneList = (struct Struct_02095924_2*)func_02011584(gameState);
    void* zone = GetZone3D_02012fe4();
    if ((_s32_div_f(zoneId, 100) * 100) == 0x170c) {
        if (*(unsigned char*)((char*)zone + Enum_0209cd50_10120) == 0) {
            if (*(unsigned short*)((char*)zone + Enum_0209cd50_10118) == 0x76c) {
                zoneId = 0x76c;
            }
        }
    }
    struct Struct_02099950* zoneMap = func_02099950(zoneList, zoneId);
    if (zoneMap != 0) {
        unsigned int baseMusicIndex = ((struct Struct_0209cd50*)zoneMap)->baseMusicIndex_d_0_;
        musicIndex = ResolveBaseMusicIndex_0209caf0(baseMusicIndex);
    }
    int overrideMusicIndex = FindZoneMusicOverride_0209cc3c(&gZoneMusicOverrides_02109be0, zoneId);
    if (overrideMusicIndex >= 0) {
        musicIndex = overrideMusicIndex;
    }
    return musicIndex;
}
