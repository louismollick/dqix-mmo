// USA: func_ov006_02159db0
#include <globaldefs.h>

struct MenuLayout_0207fdcc_2 {
#if defined(jpn)
    unsigned char unknown_0_[0x2a];
#else
    unsigned char unknown1_0_[0x36];
#endif
    unsigned short cursorTextId_36_;
};
struct Struct_02015554_2 {
    unsigned short unknown_0_;
    unsigned char unknown_2_;
};
struct KeyRepeat_02081f20_2 {
    Struct_02015554_2* unknown_0_;
    unsigned short unknown_4_;
    signed char repeatDelay_6_;
    signed char repeatInterval_7_;
    signed char repeatTimer_8_;
};
struct Struct_ov006_02159db0_2 {
    unsigned char unknown_0_[0x38];
    unsigned char unknown_38_, unknown_39_, unknown_3a_, unknown_3b_;
};
struct Struct_ov006_02159db0_3 {
    unsigned char unknown_0_[0x28];
    int unknown_28_[3];
};
struct YesNoWindow_020e280c {
    void* unknown_0_;
    void* unknown_4_;
    void* unknown_8_;
    Struct_ov006_02159db0_2* unknown_c_;
    Struct_ov006_02159db0_3* pWindow_10_;
};
struct SoundEffectManager_02108760;
extern SoundEffectManager_02108760 gSoundEffectManager_02108760;
extern "C" int OpenMenuLayoutWindow_020813ec(void*, int);
extern "C" void ResetKeyRepeat_0208203c(KeyRepeat_02081f20_2*);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*, int, int);
extern "C" void HideMenuLayoutWindow_02080c04(MenuLayout_0207fdcc_2*, int);
extern "C" void OpenYesNoWindow_020e280c(YesNoWindow_020e280c*, void*);
extern "C" void SetDisplayWindowInsideLayers_020e2d24(int*, int, int);

struct Struct_ov006_02159db0 {
#if defined(jpn)
    unsigned char unknown_0_[0xc];
    MenuLayout_0207fdcc_2* pMenuLayout_14_;
    YesNoWindow_020e280c* unknown_18_;
    unsigned char unknown_14_[0x3c - 0x14];
    short* pCursorTextId_44_;
    unsigned char unknown_40_[0x94 - 0x40];
    KeyRepeat_02081f20_2 unknown_9c_;
    unsigned char unknown_a0_[0x35e - 0xa0];
#else
    unsigned char unknown1_0_[0x14];
    MenuLayout_0207fdcc_2* pMenuLayout_14_;
    YesNoWindow_020e280c* unknown_18_;
    unsigned char unknown_1c_[0x44 - 0x1c];
    short* pCursorTextId_44_;
    unsigned char unknown_48_[0x9c - 0x48];
    KeyRepeat_02081f20_2 unknown_9c_;
    unsigned char unknown_a8_[0x35e - 0xa8];
#endif
    short previousCursorTextId_35e_;
    unsigned char unknown_360_[0x36c - 0x360];
    short yesNoTextId_36c_;
    short activeWindowId_36e_;
};

extern "C" ARM void func_ov006_02159db0(Struct_ov006_02159db0* arg0) {
    PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 5, 0);
    arg0->activeWindowId_36e_ = 7;
    arg0->previousCursorTextId_35e_ = arg0->yesNoTextId_36c_ = 0x22;
    arg0->pMenuLayout_14_->cursorTextId_36_ = arg0->yesNoTextId_36c_;
    OpenMenuLayoutWindow_020813ec(arg0->pMenuLayout_14_, arg0->activeWindowId_36e_);
    ResetKeyRepeat_0208203c(&arg0->unknown_9c_);
    arg0->pCursorTextId_44_ = 0;
    if (arg0->unknown_18_ == 0)
        return;
    HideMenuLayoutWindow_02080c04(arg0->pMenuLayout_14_, arg0->activeWindowId_36e_);
    OpenYesNoWindow_020e280c(arg0->unknown_18_, (void*)-1);
#if defined(jpn)
    Struct_ov006_02159db0_2* var0 = arg0->unknown_18_->unknown_c_;
    var0->unknown_38_ = 0xc2;
    var0->unknown_39_ = 0x48;
#endif
    SetDisplayWindowInsideLayers_020e2d24(arg0->unknown_18_->pWindow_10_->unknown_28_, 0x18, 1);
}
