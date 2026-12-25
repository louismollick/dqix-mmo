#if defined(jpn)
#define R(j,u) (j)
#define data_ov006_0215ffb4 data_ov006_02161318
#define data_ov006_0215ffc0 data_ov006_0216131b
#define data_ov006_0215ffc4 data_ov006_02161328
#define data_ov006_0215ffca data_ov006_02161336
#define data_ov006_0215ffe2 data_ov006_0216132e
#define data_ov006_0215fff4 data_ov006_02161346
#define func_ov006_021547c8 func_ov006_02155f30
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>

struct MenuLayout_0207fdcc_2 {
    char unknown_0_[R(0x2a, 0x36)];
    short cursorTextId_36_;
};

struct KeyRepeat_02081f20_2;
struct Struct_ov006_021591ec;

struct KrakPotMenu_ov006_02157a60 {
    char unknown_0_[R(0xc, 0x14)];
    MenuLayout_0207fdcc_2* unknown_14_;
    char unknown_18_[0x2c];
    short* pCursorTextId_44_;
    char unknown_48_[0x54];
    char unknown_9c_[0x64];
    char unknown_100_[R(0x26c, 0x264)];
    short unknown_364_;
    char unknown_366_[0x8];
    short activeWindowId_36e_;
    short unknown_370_;
    char unknown_372_[0x19];
    unsigned char quantity_38b_;
    char unknown_38c_[0x8];
    unsigned short unknown_394_;
};

extern "C" void ShowMenuLayoutWindow_02080c20(MenuLayout_0207fdcc_2* menuLayout, int windowId);
extern "C" void ShowIngredientListLayoutGroup_ov006_021573c8(void* layout);
extern "C" unsigned short func_ov006_021591ec(Struct_ov006_021591ec* arg0);
extern "C" short GetMenuLayoutWindowFirstSelectableTextId_02080468(void* menuLayout, int windowId);
extern "C" void DrawIngredientListPage_ov006_0215f4dc(KrakPotMenu_ov006_02157a60* menu);
extern "C" void ShowCursorIngredientInfo_ov006_0215f740(KrakPotMenu_ov006_02157a60* menu);
extern "C" void ResetKeyRepeat_0208203c(KeyRepeat_02081f20_2* keyRepeat);
extern "C" void SetMenuLayoutWindowCursorMark_02081ea4(MenuLayout_0207fdcc_2* menuLayout, int windowId, int hasCursorMark);

// USA: func_ov006_0215943c
extern "C" ARM void func_ov006_0215943c(KrakPotMenu_ov006_02157a60* arg0) {
    ShowMenuLayoutWindow_02080c20(arg0->unknown_14_, 0);
    arg0->unknown_394_ |= 0x10;
    arg0->unknown_370_ = -1;
    arg0->quantity_38b_ = 0;
    ShowIngredientListLayoutGroup_ov006_021573c8(arg0->unknown_100_);
    unsigned short var0 = func_ov006_021591ec((Struct_ov006_021591ec*)arg0);
    arg0->unknown_394_ &= ~4;
    if (var0 > 8)
        arg0->unknown_394_ |= 4;
    arg0->activeWindowId_36e_ = 0x11;
    arg0->unknown_364_ = -1;
    if (arg0->unknown_364_ < 0)
        arg0->unknown_364_ = GetMenuLayoutWindowFirstSelectableTextId_02080468(arg0->unknown_14_, arg0->activeWindowId_36e_);
    arg0->unknown_14_->cursorTextId_36_ = arg0->unknown_364_;
    DrawIngredientListPage_ov006_0215f4dc(arg0);
    ShowCursorIngredientInfo_ov006_0215f740(arg0);
    ResetKeyRepeat_0208203c((KeyRepeat_02081f20_2*)arg0->unknown_9c_);
    arg0->pCursorTextId_44_ = 0;
    SetMenuLayoutWindowCursorMark_02081ea4(arg0->unknown_14_, arg0->activeWindowId_36e_, 0);
}
