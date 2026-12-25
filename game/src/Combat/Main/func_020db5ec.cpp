#include <globaldefs.h>
#include "NitroSDK/Cache.h"

#if defined(jpn)
#define func_0203bd08 func_0203b760
#endif

extern "C" unsigned int GetOBJVRAMSize_020937f0(int isSubScreen);
extern "C" int GetOBJCharBoundaryShift_0209378c(int isSubScreen);
extern "C" void func_0203bd08(int arg0);

extern "C" int GetScreenOAMBuffer_020db2dc(int indicator, int isSubScreen);

struct Struct_020db264;
extern "C" void SetLoadingIndicatorOAMUpload_020db360(struct Struct_020db264* indicator, int isOAMUploadEnabled);

extern "C" void DrawLoadingIndicatorBackdrop_020db6e4(void* indicatorBytes, int characterIndex);

struct Struct_020db5ec;
extern "C" void UpdateLoadingSlimes_020db768(struct Struct_020db5ec* indicator, void* slimeCharacterIndex);

void DMAMemsetSynchronous(int, unsigned int, unsigned int, unsigned int);
void CleanCacheRange(const void* addr, unsigned int size);

struct Struct_020db3f4_3;
extern "C" void SetLoadingIndicatorBrightness_020db844(struct Struct_020db3f4_3* indicator, int isSubScreen, int brightness, int duration);

typedef void (*Type_01ff8b48_8)(int, int, int);
extern Type_01ff8b48_8 gLoadToOAMProcs_020f2904[];
typedef void (*Type_01ff8b48_9)(int);
extern Type_01ff8b48_9 gSetScreenLayersProcs_020f28f4[];

struct Struct_020db5ec_2 {
    unsigned char unknown_0_[0x3c];
    unsigned char isSubScreen_3c_;
    unsigned char unknown_3d_[0x51 - 0x3c - 1];
    unsigned char isDisplayed_51_;
    unsigned char unknown_52_[0x53 - 0x51 - 1];
    unsigned char isScreenBlanked_53_;
    unsigned char unknown_54_[0x58 - 0x53 - 1];
    unsigned int displayScreenLayers_58_;
};

// USA: DrawLoadingIndicator_020db5ec
extern "C" ARM void DrawLoadingIndicator_020db5ec(struct Struct_020db5ec_2* indicator) {
    if (indicator->isDisplayed_51_ == 0) return;
    unsigned int objVRAMSize = GetOBJVRAMSize_020937f0(indicator->isSubScreen_3c_);
    int charBoundaryShift = GetOBJCharBoundaryShift_0209378c(indicator->isSubScreen_3c_);
    int slimeCharacterIndex = (objVRAMSize - 0xb80) >> charBoundaryShift;
    int backdropCharacterIndex = (objVRAMSize - 0x800) >> charBoundaryShift;
    func_0203bd08(charBoundaryShift);
    int oamBuffer = GetScreenOAMBuffer_020db2dc((int)indicator, indicator->isSubScreen_3c_);
    SetLoadingIndicatorOAMUpload_020db360((struct Struct_020db264*)indicator, 0);
    if (indicator->isScreenBlanked_53_ != 0) {
        DrawLoadingIndicatorBackdrop_020db6e4(indicator, backdropCharacterIndex);
    }
    UpdateLoadingSlimes_020db768((struct Struct_020db5ec*)indicator, (void*)slimeCharacterIndex);
    CleanInvalidateCacheRange((const void*)((const void*)oamBuffer), 0xe0);
    gLoadToOAMProcs_020f2904[indicator->isSubScreen_3c_](oamBuffer, 0, 0xe0);
    CleanCacheRange((const void*)oamBuffer, 0xe0);
    DMAMemsetSynchronous(3, oamBuffer + 0x20, 0xc0, 0x60);
    SetLoadingIndicatorBrightness_020db844((struct Struct_020db3f4_3*)indicator, indicator->isSubScreen_3c_, 0, 0);
    gSetScreenLayersProcs_020f28f4[indicator->isSubScreen_3c_](indicator->displayScreenLayers_58_);
}
