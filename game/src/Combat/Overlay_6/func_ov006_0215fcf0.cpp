// USA: func_ov006_0215fcf0
#include <globaldefs.h>

struct MenuLayout_02081164;
struct MenuLayout_0207fdcc_2;
extern "C" void SetMenuLayoutTextStringId_0208103c(void*, int, int);
extern "C" void SetMenuLayoutTextAlignment_02080798(void*, int, int);
extern "C" void SetMenuLayoutWindowFrameless_02081164(MenuLayout_02081164*, int, int);
extern "C" int OpenMenuLayoutWindow_020813ec(void*, int);
extern "C" void SetMenuLayoutWindowPalette_02080c68(void*, int, int);
extern "C" void ShowMenuLayoutWindow_02080c20(MenuLayout_0207fdcc_2*, int);

struct Struct_ov006_0215fcf0 {
#if defined(jpn)
    unsigned char unknown_0_[0xc];
    void* pMenuLayout_14_;
    unsigned char unknown_10_[0x386 - 0x10];
#else
    unsigned char unknown1_0_[0x14];
    void* pMenuLayout_14_;
    unsigned char unknown_18_[0x386 - 0x18];
#endif
    unsigned char sortOrder_386_;
};

extern "C" ARM void func_ov006_0215fcf0(Struct_ov006_0215fcf0* arg0) {
    void* var0 = arg0->pMenuLayout_14_;
    int var1 = (short)(arg0->sortOrder_386_ + 0x29);
    SetMenuLayoutTextStringId_0208103c(var0, 0x5a, var1);
#if !defined(jpn)
    SetMenuLayoutTextAlignment_02080798(var0, 0x5a, 1);
#endif
    SetMenuLayoutWindowFrameless_02081164((MenuLayout_02081164*)var0, 0xf, 1);
    OpenMenuLayoutWindow_020813ec(var0, 0xf);
    SetMenuLayoutWindowPalette_02080c68(var0, 0xf, 2);
    ShowMenuLayoutWindow_02080c20((MenuLayout_0207fdcc_2*)var0, 0xf);
}
