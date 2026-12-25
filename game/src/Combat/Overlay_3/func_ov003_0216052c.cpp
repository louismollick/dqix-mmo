#include <globaldefs.h>

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif
#if defined(jpn)
enum { Enum_ov003_0216052c_40 = 0x20 };
enum { Enum_ov003_0216052c_804 = 0x20c };
enum { Enum_ov003_0216052c_808 = 0x210 };
enum { Enum_ov003_0216052c_1124 = 0x28c };
#else
enum { Enum_ov003_0216052c_40 = 0x28 };
enum { Enum_ov003_0216052c_804 = 0x324 };
enum { Enum_ov003_0216052c_808 = 0x328 };
enum { Enum_ov003_0216052c_1124 = 0x464 };
#endif

struct MenuLayout_0207fdcc_2;

extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" int IsMenuLayoutWindowOpen_020811d0(struct MenuLayout_0207fdcc_2* menuLayout, int windowId);
extern "C" void GetMenuLayoutTextRect_02080a6c(void* menuLayout, int windowId, short textId, short* outX, short* outY, short* outWidth, short* outHeight);
extern "C" void func_ov003_021604f4(char* arg0, int arg1, int arg2, short arg3, unsigned char arg4);

struct Struct_ov003_0216052c {
    short unknown_0_[3];
};

struct Struct_ov003_0217f3ec {
    char unknown_0_[Enum_ov003_0216052c_40];
    struct Struct_ov003_0216052c unknown_28_;
};

extern struct Struct_ov003_0217f3ec data_ov003_0217f3ec;
extern short gWirelessEntryTextIds_ov003_0217f448[3][2];

struct Struct_ov003_0216052c_2 {
    char unknown_0_[Enum_ov003_0216052c_804];
    struct MenuLayout_0207fdcc_2* unknown_324_;
    char unknown_328_[Enum_ov003_0216052c_1124 - Enum_ov003_0216052c_808];
    unsigned int unknown_464_;
};

// USA: func_ov003_0216052c
extern "C" ARM void func_ov003_0216052c(struct Struct_ov003_0216052c_2* arg0) {
    if (arg0->unknown_324_ == NULL) {
        return;
    }
    if (IsLocalWirelessOn_0202b7d8((int*)func_0202ae18()) != 0) {
        return;
    }
    struct MenuLayout_0207fdcc_2* var0 = arg0->unknown_324_;
    if (!(arg0->unknown_464_ & 0x10000)) {
        return;
    }
    struct Struct_ov003_0216052c var1 = data_ov003_0217f3ec.unknown_28_;
    for (int var2 = 0; var2 < 3; var2++) {
        short var3 = var1.unknown_0_[var2];
        if (IsMenuLayoutWindowOpen_020811d0(var0, var3)) {
            unsigned char var4 = 1;
            for (unsigned char var5 = 0; var5 < 2; var5++) {
                short var6 = gWirelessEntryTextIds_ov003_0217f448[var2][var5];
                if (var6 >= 0) {
                    short var7, var8, var9, var10;
                    GetMenuLayoutTextRect_02080a6c(var0, var3, var6, &var7, &var8, &var9, &var10);
#if !defined(jpn)
                    var10 = (16 - var10) >> 1;
#endif
                    short var11 = var7 + var9 + 6;
#if defined(jpn)
                    short var12 = var8 - 3;
#else
                    short var12 = var8 - var10 + 1;
#endif
                    func_ov003_021604f4((char*)arg0, var11, var12, 0, var4++);
                }
            }
            return;
        }
    }
}
