#include <globaldefs.h>

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

extern "C" void SaveAndDisableVCounterInterrupt_020d8654();

struct Struct_020db894;
extern "C" void SaveScreenLayers_020db964(Struct_020db894* indicator);

struct Struct_020db3f4_3;
extern "C" void SetLoadingIndicatorBrightness_020db844(Struct_020db3f4_3* indicator, int isSubScreen, int brightness, int duration);

extern "C" void ClearScreenOAM_020db304(int indicator, int isSubScreen);

struct GlobalFlags_02038598_4;
extern "C" GlobalFlags_02038598_4* func_020d6c00();
extern "C" void ClearGlobalFlags_020466f4(GlobalFlags_02038598_4* globalFlags, unsigned int mask);

struct Struct_020dafd4;
extern "C" void ResetLoadingIndicatorState_020db0c4(Struct_020dafd4* indicator);

extern "C" void ForceUpdateAndApplyBrightness_020db814(void* arg0);

extern "C" void RestoreVCounterInterrupt_020d8694();

typedef void (*Type_0200f3a4_2)(int);
typedef int (*Type_01ff8b48_5)(void);
extern Type_0200f3a4_2 gLoadToObjStandardPaletteProcs_020f28dc[];
extern Type_01ff8b48_5 gReadScreenLayersProcs_020f28fc[];
extern Type_0200f3a4_2 gSetScreenLayersProcs_020f28f4[];

struct Struct_020db894_2 {
    char unknown_0_[0x3c];
    unsigned char isSubScreen_3c_;
    char unknown_3d_[0x51 - 0x3d];
    unsigned char isDisplayed_51_;
    unsigned char unknown_52_;
    unsigned char isScreenBlanked_53_;
    char unknown_54_[0x5c - 0x54];
    int savedMainScreenLayers_5c_;
    int savedSubScreenLayers_60_;
    unsigned char isOBJLayerAlreadyShown_64_;
    char unknown_65_[0x6a - 0x65];
    short brightness_6a_;
};

// USA: HideLoadingIndicator_020db894
extern "C" ARM void HideLoadingIndicator_020db894(Struct_020db894_2* indicator) {
    if (!indicator->isDisplayed_51_) {
        return;
    }
    SaveAndDisableVCounterInterrupt_020d8654();
    SaveScreenLayers_020db964((Struct_020db894*)indicator);
    if (indicator->isScreenBlanked_53_) {
        SetLoadingIndicatorBrightness_020db844((Struct_020db3f4_3*)indicator, indicator->isSubScreen_3c_, indicator->brightness_6a_, 0);
        gLoadToObjStandardPaletteProcs_020f28dc[6](indicator->savedMainScreenLayers_5c_);
        gLoadToObjStandardPaletteProcs_020f28dc[7](indicator->savedSubScreenLayers_60_);
    } else if (!indicator->isOBJLayerAlreadyShown_64_) {
        int screenLayers = gReadScreenLayersProcs_020f28fc[indicator->isSubScreen_3c_]();
        screenLayers &= ~0x10;
        gSetScreenLayersProcs_020f28f4[indicator->isSubScreen_3c_](screenLayers);
    }
    ClearScreenOAM_020db304((int)indicator, indicator->isSubScreen_3c_);
    ClearGlobalFlags_020466f4(func_020d6c00(), 0x8000);
    ResetLoadingIndicatorState_020db0c4((Struct_020dafd4*)indicator);
    ForceUpdateAndApplyBrightness_020db814(indicator);
    RestoreVCounterInterrupt_020d8694();
}
