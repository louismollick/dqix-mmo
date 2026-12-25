#include <globaldefs.h>
#include "Input/Input.h"

#define RG(u, j) (u)
#define OBJ (var0 + 0x2c8 + 0xc00)
#define PAGES 44

class Struct_ov002_0215bba8_2 {
public:
    char unknown_0_[0x1bb8];
};

typedef void (Struct_ov002_0215bba8_2::*Type_ov002_0215bba8)(void *buf, int flag);

struct Struct_ov002_0216cb18 {
    int unknown_0_;
    int unknown_4_;
};

extern Type_ov002_0215bba8 data_ov002_0216d10c[PAGES];
extern unsigned int gMenuTextBuilderInitFlags_ov002_0216d3b0[2];
extern Type_ov002_0215bba8 gNullMemberFunctionPointer_020e6d5c;
extern Struct_ov002_0216cb18 data_ov002_0216cb18[];
extern Struct_ov002_0216cb18 data_ov002_0216cb1c[];

extern "C" void *memset(void *arg0, int arg1, unsigned int arg2);
extern "C" unsigned char *FindTextWindow_0205d81c(char *windowManager, unsigned char windowId);
struct Struct_ov002_0215bba8_3;
extern "C" void SetTextWindowText_0205d5d0(Struct_ov002_0215bba8_3*, int, int, int, unsigned char);
#define APPLY(s, k, t) SetTextWindowText_0205d5d0(s, k, t, 0, 0)

struct Struct_ov002_0215bba8 {
    char unknown_0_[0x34];
    int unknown_34_;
};
// USA: func_ov002_0215bba8
extern "C" ARM void func_ov002_0215bba8(Struct_ov002_0215bba8_2 *arg0) {
    char *var0 = (char *) arg0;
    int var1   = *(int *) (var0 + 0x1000 + RG(0xbc8, 0xa90));
    if (var1 == 0) {
        return;
    }
    int var2 = 0;
    if (var1 == 2) {
        if (g_touchInput.isRepeatValid_ != 0 && g_touchInput.currentReading_.isHeld != 0) {
            Struct_ov002_0215bba8 *var3 = (Struct_ov002_0215bba8 *) OBJ + 1;
            var3--;
            if (var3->unknown_34_ < 0) {
                return;
            }
        }
        var2 = 1;
    }
    memset(*(void **) (var0 + 0x1000 + RG(0xbd0, 0xa98)), 0, RG(0x960, 0x800));
    if (!(gMenuTextBuilderInitFlags_ov002_0216d3b0[0] & 1)) {
        Type_ov002_0215bba8 var4      = gNullMemberFunctionPointer_020e6d5c;
        data_ov002_0216d10c[0]  = var4;
        data_ov002_0216d10c[23] = var4;
        data_ov002_0216d10c[30] = var4;
        data_ov002_0216d10c[36] = var4;
        data_ov002_0216d10c[40] = var4;
        data_ov002_0216d10c[41] = var4;
        data_ov002_0216d10c[42] = var4;
        data_ov002_0216d10c[43] = var4;
        gMenuTextBuilderInitFlags_ov002_0216d3b0[0] |= 1;
    }
    int var5 = *(int *) (var0 + 0x1000 + RG(0xbb8, 0xa80));
    if (data_ov002_0216d10c[var5] == 0) {
        return;
    }
    if (FindTextWindow_0205d81c(OBJ, (unsigned char) var5) != 0) {
        (arg0->*data_ov002_0216d10c[*(int *) (var0 + 0x1000 + RG(0xbb8, 0xa80))])(*(void **) (var0 + 0x1000 + RG(0xbd0, 0xa98)), var2);
        APPLY((Struct_ov002_0215bba8_3*)OBJ, (unsigned char) *(int *) (var0 + 0x1000 + RG(0xbb8, 0xa80)), (int)(*(void **) (var0 + 0x1000 + RG(0xbd0, 0xa98))));
    }
    if (*(int *) (var0 + 0x1000 + RG(0xbcc, 0xa94)) == 0) {
        return;
    }
    for (int var6 = 0; data_ov002_0216cb18[var6].unknown_0_ >= 0; var6++) {
        if (*(int *) (var0 + 0x1000 + RG(0xbb8, 0xa80)) == data_ov002_0216cb18[var6].unknown_0_) {
            int var7 = data_ov002_0216cb1c[var6].unknown_0_;
            memset(*(void **) (var0 + 0x1000 + RG(0xbd0, 0xa98)), 0, RG(0x960, 0x800));
            if (data_ov002_0216d10c[var7] == 0) {
                break;
            }
            if (FindTextWindow_0205d81c(OBJ, var7) == 0) {
                continue;
            }
            (arg0->*data_ov002_0216d10c[var7])(*(void **) (var0 + 0x1000 + RG(0xbd0, 0xa98)), var2);
            APPLY((Struct_ov002_0215bba8_3*)OBJ, (unsigned char) var7, (int)(*(void **) (var0 + 0x1000 + RG(0xbd0, 0xa98))));
        }
    }
    *(int *) (var0 + 0x1000 + RG(0xbcc, 0xa94)) = 0;
}
