#include <globaldefs.h>


#include "GameState/GameState.h"
#include "NitroSDK/Graphics.h"




struct GlobalFlags_02012de8;

extern "C" void *GetBGVRAMManager_0203b628();
extern "C" void *GetZone3D_02012fe4();
extern "C" void *func_020d6c00();
extern "C" int func_02046708(GlobalFlags_02012de8 *globalFlags, unsigned int mask);
extern "C" void *func_0202ae18();
extern "C" int IsLocalWirelessOn_0202b7d8(int *wireless);
extern "C" void DrawMetatileAt_0202756c(void *subScreenDisplay, int positionX, int positionY, int metatileIndex, unsigned char destinationObjIndex, unsigned char priority,
                              unsigned short palette, unsigned char rotScaleDataIndex, int scaleX, int scaleY);

struct Struct_020e0f74 {
    unsigned char unknown1_0_[0x765];
    unsigned char unknown_765_;
    unsigned short unknown_766_;
    unsigned char unknown_768_;
};

enum { Enum_020e0f74_38 = 0x26, Enum_020e0f74_51 = 0x33, Enum_020e0f74_65 = 0x41, Enum_020e0f74_5 = 5, Enum_020e0f74_30 = 30, Enum_020e0f74_129 = 129 };

// USA: func_020e0f74
extern "C" ARM void func_020e0f74(void *arg0) {
    Struct_020e0f74 *var0 = static_cast<Struct_020e0f74 *>(arg0);
    GameState::GetInstance();
    GetBGVRAMManager_0203b628();
    GetZone3D_02012fe4();
    if (func_02046708(static_cast<GlobalFlags_02012de8 *>(func_020d6c00()), 0x41)) {
        return;
    }

    if (var0->unknown_768_) {
        DISPCNTSUB = (DISPCNTSUB & ~0x1f00) | 0x1300;
    } else {
        DISPCNTSUB = (DISPCNTSUB & ~0x1f00) | 0x200;
    }
    if (!var0->unknown_765_) {
        return;
    }

    int *var1 = static_cast<int *>(func_0202ae18());
    int var2      = 5;
    if (IsLocalWirelessOn_0202b7d8(var1)) {
        var2 += 14;
    }
    DrawMetatileAt_0202756c(arg0, var2 << 12, 5 << 12, 0, 0x1f, 1, 0xff, 0xff, 0x1000, 0x1000);
    DrawMetatileAt_0202756c(arg0, 106 << 12, 130 << 12, 1, Enum_020e0f74_38, 1, 0xff, 0xff, 0x1000, 0x1000);

    if (var0->unknown_766_ < 1000 && var0->unknown_766_ != 0) {
        int var3 = Enum_020e0f74_30;
        if (IsLocalWirelessOn_0202b7d8(var1)) {
            var3 += 11;
        }
        DrawMetatileAt_0202756c(arg0, Enum_020e0f74_5 << 12, var3 << 12, 2, Enum_020e0f74_51, 1, 0xff, 0xff, 0x1000, 0x1000);
    }
    DrawMetatileAt_0202756c(arg0, 0, Enum_020e0f74_129 << 12, 3, Enum_020e0f74_65, 1, 0xff, 0xff, 0x1000, 0x1000);
}
