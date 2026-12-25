#include <globaldefs.h>
#include "Graphics/OBJSpriteSet.h"

extern "C" int GetMenuCursorItemCount_0205bafc(void* cursor);

// USA: func_ov023_021dab5c
extern "C" ARM void func_ov023_021dab5c(void* arg0, int arg1, int arg2, int arg3, int arg4) {
    char* var13 = (char*)arg0;
    int var14 = arg4 << 12;
    int var15 = arg1 << 12;
    int var16 = arg2 << 12;
    int var17, var18, var19, var20;

    if (*(signed char*)(var13 + 0xc58) == 1) {
        int var21 = var15 + (arg3 << 12);
        int var22 = var16 + var14;
        var17 = var15 - 0x7000;
        var18 = var16 - 0x7000;
        var19 = var21 - 0x1000;
        var20 = var22 - 0x1000;
        if (GetMenuCursorItemCount_0205bafc(var13 + 0xbec) == 8 && *(int*)(var13 + 0xbf8) == 1) {
            var17 = var15 - 0x4000;
            var18 = var16 - 0x4000;
            var19 = var21 - 0x4000;
            var20 = var22 - 0x4000;
        }
    } else {
        int var23 = var15 + (arg3 << 12);
        int var24 = var16 + var14;
        var17 = var15 - 0x4000;
        var18 = var16 - 0x4000;
        var19 = var23 - 0x4000;
        var20 = var24 - 0x4000;
    }

    char* var25 = *(char**)(var13 + 0x7e8);
    *(int*)(var25 + 0x35c) = var17;
    *(int*)(var25 + 0x360) = var18;
    *(int*)(var25 + 0x384) = var19;
    *(int*)(var25 + 0x388) = var18;
    *(int*)(var25 + 0x3ac) = var17;
    *(int*)(var25 + 0x3b0) = var20;
    *(int*)(var25 + 0x3d4) = var19;
    *(int*)(var25 + 0x3d8) = var20;

    int var26;
    for (var26 = 0; var26 < 4; var26++) {
        ((OBJSpriteSet*)(*(void**)(var13 + 0x7e4)))->DrawMetatile((OBJSpriteSet::Metatile*)(var25 + (var26 + 0x15) * 0x28));
    }
}
