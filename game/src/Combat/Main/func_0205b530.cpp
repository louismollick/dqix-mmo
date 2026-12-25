#include "host.h"
#include <globaldefs.h>
struct CanvasRect_0205b1ac { int characterOffset_0_; short x_4_, y_6_, width_8_, height_a_; };
struct Struct_0205b530 { unsigned char* pCharacterData_0_; CanvasRect_0205b1ac* pRects_4_; unsigned char rectCount_8_; };
extern "C" CanvasRect_0205b1ac* FindCanvasRect_0205b1ac(CanvasRect_0205b1ac*, unsigned int, int, int);
// USA: func_0205b530
extern "C" ARM void func_0205b530(Struct_0205b530* arg0, unsigned char* arg1, short arg2, short arg3) {
    if (!arg1) return;
    host_window_tile(arg0, arg1, arg2, arg3, 0);
    unsigned char* var1 = arg0->pCharacterData_0_;
    unsigned char var0 = arg0->rectCount_8_;
    CanvasRect_0205b1ac* var2 = arg0->pRects_4_;
    short var3;
    for (short var4 = 0; var4 < 8; arg1 += 4, arg3++, var4++) {
        var3 = arg2;
        for (short var5 = 0; var5 < 8; var3++, var5++) {
            CanvasRect_0205b1ac* var6 = FindCanvasRect_0205b1ac(var2, var0, var3, arg3);
            if (var6) {
                unsigned char* var14 = var1 + var6->characterOffset_0_;
                short var7 = var3 - var6->x_4_;
                short var8 = arg3 - var6->y_6_;
                short var9 = var6->width_8_ >> 3;
                var14 += ((var8 >> 3) * var9 + (var7 >> 3)) << 5;
                short var11 = var7 & 7;
                short var12 = var8 & 7;
                int var13 = (var12 << 2) + (var11 >> 1);
                unsigned char* var23 = var14 + var13;
                int var15 = arg1[var5 >> 1];
                unsigned char var16;
                if (var7 & 1) {
                    if (var5 & 1) var16 = var15 & 0xf0; else var16 = (var15 << 4) & 0xf0;
                    if (var16) { *var23 &= 15; *var23 |= var16; }
                } else {
                    if (var5 & 1) var16 = (var15 >> 4) & 15; else var16 = var15 & 15;
                    if (var16) { *var23 &= 0xf0; *var23 |= var16; }
                }
            }
        }
    }
}
