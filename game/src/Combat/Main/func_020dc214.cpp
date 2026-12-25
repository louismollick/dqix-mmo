#include <globaldefs.h>
#include "Resource/GameResources.h"

#if defined(jpn)
enum { Enum_020dc214_1744 = 0x4c0 };
#else
enum { Enum_020dc214_1744 = 0x6d0 };
#endif


extern "C" void* GetZone3D_02012fe4(void);
struct Struct_02022d78;
extern "C" void StartMapDisplayMode_02022d78(struct Struct_02022d78*, int);
extern "C" int func_0201b588(int);

// USA: StartRequestedMapDisplay_020dc214
extern "C" ARM void StartRequestedMapDisplay_020dc214(int requestedMap) {
    int gameResources = (int)GetGameResources();
    void* subScreenDisplayData = *(void**)(gameResources + 0x3000 + Enum_020dc214_1744);
    unsigned short zoneId = *(unsigned short*)GetZone3D_02012fe4();
    struct Struct_02022d78* subScreenDisplay = (struct Struct_02022d78*)subScreenDisplayData;
    if (requestedMap == 1) {
        StartMapDisplayMode_02022d78(subScreenDisplay, 1);
        return;
    }
    if (requestedMap == 2) {
        StartMapDisplayMode_02022d78(subScreenDisplay, 4);
        return;
    }
    if (requestedMap != 0) {
        return;
    }
    if (func_0201b588(zoneId)) {
        StartMapDisplayMode_02022d78(subScreenDisplay, 3);
        return;
    }
    if (zoneId == 0x2710 || zoneId == 0x2774) {
        StartMapDisplayMode_02022d78(subScreenDisplay, 4);
    } else {
        StartMapDisplayMode_02022d78(subScreenDisplay, 0);
    }
}
