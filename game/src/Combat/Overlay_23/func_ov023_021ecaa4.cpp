#include <globaldefs.h>
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

struct GameResources;
void SetMainBrightness(GameResources*, int, int);
void SetSubBrightness(GameResources*, int, int);
int IsBrightnessTransitionActive(GameResources*);
extern "C" int IsJinglePlaying_0209ca2c(void* manager);
extern "C" void ColorEffect_ConfigureBrightnessAdjust(unsigned short*, int, int);
struct TextWindowManager_0205d6a0;
extern "C" void CloseTextWindows_0205d6a0(struct TextWindowManager_0205d6a0* windowManager, int isAll);
struct GlobalFlags_02038598_4;
extern "C" void ClearGlobalFlags_020466f4(struct GlobalFlags_02038598_4* globalFlags, unsigned int mask);
extern "C" void* func_020d6c00(void);
extern int gMusicManager_02109bf4;

struct Struct_ov023_021ecaa4 {
    char unknown_0_[0x60];
    unsigned char unknown_60_0_ : 4;
    unsigned char unknown_60_4_ : 4;
    char unknown_61_[0xc0 - 0x61];
    unsigned char isSubScreen_c0_0_ : 4;
    unsigned char unknown_c0_4_ : 4;
    char unknown_c1_[0x430 - 0xc1];
    unsigned char kind_430_;
    char unknown_431_[0x432 - 0x431];
    unsigned char step_432_;
    char unknown_433_[0x438 - 0x433];
    unsigned short flags_438_;
    char unknown_43a_[0x44a - 0x43a];
    unsigned char isCloseRequested_44a_;
};

// USA: UpdateAccoladeClose_ov023_021ecaa4
extern "C" ARM void UpdateAccoladeClose_ov023_021ecaa4(Struct_ov023_021ecaa4* display) {
    GameResources* resources = GetGameResources();
    unsigned char step = display->step_432_;
    if (step == 0) {
        if (display->unknown_60_0_ == 0)
            SetMainBrightness(resources, -16, 15);
        else
            SetSubBrightness(resources, -16, 15);
        display->step_432_++;
    }
    if (step != 1) return;
    if (IsBrightnessTransitionActive(resources)) return;
    if (display->isCloseRequested_44a_ != 0) {
        if (!(display->kind_430_ == 0 || display->kind_430_ == 1)) {
            if (IsJinglePlaying_0209ca2c((void*)&gMusicManager_02109bf4)) return;
        }
        if (!(display->flags_438_ & 0x20)) {
            if (display->isSubScreen_c0_0_ == 0)
                ColorEffect_ConfigureBrightnessAdjust((unsigned short*)0x4000050, 0x17, 0);
            else
                ColorEffect_ConfigureBrightnessAdjust((unsigned short*)0x4001050, 0x17, 0);
        }
    }
    CloseTextWindows_0205d6a0((struct TextWindowManager_0205d6a0*)((char*)display + 0xc4), 1);
    display->flags_438_ |= 4;
    if (display->flags_438_ & 0x10)
        ClearGlobalFlags_020466f4((struct GlobalFlags_02038598_4*)func_020d6c00(), 1);
    display->step_432_++;
}
