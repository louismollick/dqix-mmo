#include <globaldefs.h>

struct MenuLayout_0207fdcc_2 {
#if defined(jpn)
    char unknown1_0_[0x2a];
#else
    char unknown_0_[0x36];
#endif
    short cursorTextId_36_;
};
extern "C" int IsMenuLayoutWindowOpen_020811d0(struct MenuLayout_0207fdcc_2* menuLayout, int windowId);
extern "C" short GetMenuLayoutWindowFirstSelectableTextId_02080468(void* menuLayout, int windowId);
extern "C" void OpenMenuLayoutWindow_020813ec(void* menuLayout, int windowId);
extern "C" void SetMenuLayoutWindowPalette_02080c68(void* menuLayout, int windowId, int palette);
extern "C" void CloseMenuLayoutWindow_0207fdcc(struct MenuLayout_0207fdcc_2* menuLayout, int windowId);

struct KeyRepeat_02081f20_2;
extern "C" void ResetKeyRepeat_0208203c(struct KeyRepeat_02081f20_2* keyRepeat);

struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern struct SoundEffectManager_02108760 gSoundEffectManager_02108760;

extern "C" int IsShopConfirmPressed_ov003_021765b4(void* shop);
extern "C" int IsShopCancelPressed_ov003_021766e8(void* shop);

struct Struct_ov003_0217a280 {
#if defined(jpn)
    char unknown_0_[0x808];
#else
    char unknown1_0_[0x88c];
#endif
    char unknown_88c_[0x89c - 0x88c];
    struct MenuLayout_0207fdcc_2* unknown_89c_;
    char unknown_8a0_[0xff8 - 0x8a0];
    short* unknown_ff8_;
    short unknown_ffc_;
    short unknown_ffe_;
    char unknown_1000_[4];
    short unknown_1004_;
    char unknown_1006_[6];
    short unknown_100c_;
    char unknown_100e_[4];
    short unknown_1012_;
    char unknown_1014_[0x1036 - 0x1014];
    short unknown_1036_;
    char unknown_1038_[6];
    unsigned char unknown_103e_;
    unsigned char unknown_103f_;
    char unknown_1040_[6];
    unsigned short unknown_1046_;
};

// USA: func_ov003_0217a280
extern "C" ARM void func_ov003_0217a280(struct Struct_ov003_0217a280* arg0) {
    struct MenuLayout_0207fdcc_2* var0 = arg0->unknown_89c_;
    if (arg0->unknown_103f_ == 0) {
        arg0->unknown_ffe_ = 2;
        if (IsMenuLayoutWindowOpen_020811d0(var0, arg0->unknown_ffe_) == 0) {
            if (arg0->unknown_1004_ < 0) {
                arg0->unknown_1004_ = GetMenuLayoutWindowFirstSelectableTextId_02080468(var0, arg0->unknown_ffe_);
            }
            var0->cursorTextId_36_ = arg0->unknown_1004_;
            OpenMenuLayoutWindow_020813ec(var0, arg0->unknown_ffe_);
            SetMenuLayoutWindowPalette_02080c68(var0, arg0->unknown_ffe_, 1);
            arg0->unknown_ffc_ = arg0->unknown_ffe_;
        }
        arg0->unknown_ffe_ = 0x10;
        if (arg0->unknown_100c_ < 0) {
            arg0->unknown_100c_ = GetMenuLayoutWindowFirstSelectableTextId_02080468(var0, arg0->unknown_ffe_);
        }
        var0->cursorTextId_36_ = arg0->unknown_100c_;
        OpenMenuLayoutWindow_020813ec(var0, arg0->unknown_ffe_);
        ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2*)arg0->unknown_88c_);
        arg0->unknown_ff8_ = 0;
        arg0->unknown_103f_++;
    } else if (arg0->unknown_103f_ == 1) {
        arg0->unknown_ff8_ = &arg0->unknown_100c_;
        if (IsShopConfirmPressed_ov003_021765b4(arg0)) {
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760, 1, 0);
            ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2*)arg0->unknown_88c_);
            arg0->unknown_ff8_ = 0;
            switch (arg0->unknown_100c_) {
            case 0x76:
                arg0->unknown_ffc_ = arg0->unknown_ffe_;
                arg0->unknown_1036_ = 0xb;
                arg0->unknown_103e_ = 4;
                arg0->unknown_103f_ = 0;
                arg0->unknown_1046_ |= 0x20;
                break;
            case 0x77:
                arg0->unknown_ffc_ = arg0->unknown_ffe_;
                arg0->unknown_1036_ = 0xc;
                arg0->unknown_103e_ = 7;
                arg0->unknown_103f_ = 0;
                arg0->unknown_1012_ = -1;
                arg0->unknown_1046_ |= 0x20;
                break;
            }
        } else if (IsShopCancelPressed_ov003_021766e8(arg0)) {
            ResetKeyRepeat_0208203c((struct KeyRepeat_02081f20_2*)arg0->unknown_88c_);
            arg0->unknown_ff8_ = 0;
            arg0->unknown_1036_ = 0xa;
            arg0->unknown_103e_ = 1;
            arg0->unknown_103f_ = 0;
            CloseMenuLayoutWindow_0207fdcc(var0, arg0->unknown_ffe_);
        }
    }
}
