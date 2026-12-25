#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov003_0217577c_4171 = 0xfc7 };
enum { Enum_ov003_0217577c_4172 = 0xfc8 };
enum { Enum_ov003_0217577c_2204 = 0x818 };
#else
enum { Enum_ov003_0217577c_4171 = 0x104b };
enum { Enum_ov003_0217577c_4172 = 0x104c };
enum { Enum_ov003_0217577c_2204 = 0x89c };
#endif

struct MenuLayout_0207fdcc_2;
struct TextWindow_0207fdcc;
extern "C" struct TextWindow_0207fdcc* FindMenuLayoutWindow_02081da8(struct MenuLayout_0207fdcc_2* menuLayout, int windowId);
extern "C" int IsTextWindowReady_0204c7cc(unsigned char* textWindow);
extern "C" void GetMenuLayoutTextPosition_020809c4(void* menuLayout, int windowId, int textId, short* outX, short* outY);
extern "C" void DrawShopMetatileAt_ov003_0217585c(void* shop, int x, int y, int metatileIndex, unsigned char destinationObjIndex);

struct Struct_ov003_0217577c {
    char unknown_0_[Enum_ov003_0217577c_2204];
    struct MenuLayout_0207fdcc_2* unknown_89c_;
};

// USA: func_ov003_0217577c
extern "C" ARM void func_ov003_0217577c(void* arg0) {
    Struct_ov003_0217577c* var0 = (Struct_ov003_0217577c*)arg0;
    struct MenuLayout_0207fdcc_2* var1 = var0->unknown_89c_;
    struct TextWindow_0207fdcc* var2 = FindMenuLayoutWindow_02081da8(var1, 9);
    if (var2 == 0) return;
    if (!IsTextWindowReady_0204c7cc((unsigned char*)var2)) return;

    short var3, var4;
    int var5 = 0;
    if (*(unsigned char*)((char*)arg0 + Enum_ov003_0217577c_4171) != 0) var5 = 1;
    GetMenuLayoutTextPosition_020809c4(var1, 9, 0x58, &var3, &var4);
    DrawShopMetatileAt_ov003_0217585c(arg0, var3 + var5, var4 + var5, 0x1d, 0x1e);

    int var6 = 0;
    if (*(unsigned char*)((char*)arg0 + Enum_ov003_0217577c_4172) != 0) var6 = 1;
    GetMenuLayoutTextPosition_020809c4(var1, 9, 0x59, &var3, &var4);
    DrawShopMetatileAt_ov003_0217585c(arg0, var3 + var6, var4 + var6, 0x1e, 0x1f);
}
