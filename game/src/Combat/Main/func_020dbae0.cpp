#include <globaldefs.h>
#include "NitroSDK/OverlayId.h"
#include "Resource/GameResources.h"

struct Struct_020db894;
struct Struct_020db264;
struct Struct_020db3f4_3;
struct Struct_020db5ec_2;
struct Struct_020db3f4;

extern "C" void SaveScreenLayers_020db964(Struct_020db894* indicator);
extern "C" int IsOverlayLoaded_020a18f4(unsigned int overlayId);
extern "C" void HideLoadingIndicator_020db894(void* indicator);
extern "C" int GetLoadingIndicatorScreen_020db9a8(Struct_020db264* indicator);
extern "C" void ShowLoadingIndicator_020db3f4(Struct_020db3f4* indicator);
extern "C" void SaveAndDisableVCounterInterrupt_020d8654(void);
extern "C" void SetLoadingIndicatorBrightness_020db844(Struct_020db3f4_3* indicator, int isSubScreen, int brightness, int duration);
extern "C" void SetLoadingIndicatorRequest_020db264(void* indicator, int isShown, int isFadeWaitSkipped, int isScreenBlanked, int isMainScreenForced);
extern "C" void RestoreVCounterInterrupt_020d8694(void);
extern "C" void DrawLoadingIndicator_020db5ec(Struct_020db5ec_2* indicator);
extern "C" void ForceUpdateAndApplyBrightness_020db814(void*);

// USA: UpdateLoadingIndicator_020dbae0
extern "C" ARM void UpdateLoadingIndicator_020dbae0(void* indicator) {
    char* indicatorBytes = (char*)indicator;
    SaveScreenLayers_020db964((Struct_020db894*)indicator);
    if (!IsOverlayLoaded_020a18f4(OVERLAY_ID(17))) {
        return;
    }
    void* gameResources = GetGameResources();
    if (*(unsigned char*)(indicatorBytes + 0x50) == 0 || gameResources == NULL) {
        HideLoadingIndicator_020db894(indicator);
        return;
    }
    if (*(unsigned char*)(indicatorBytes + 0x52) == 0) {
        short showDelay = *(short*)(indicatorBytes + 0x68);
        if (showDelay < 0) {
            return;
        }
        if (showDelay > 0) {
            *(short*)(indicatorBytes + 0x68) = showDelay - 1;
            HideLoadingIndicator_020db894(indicator);
            return;
        }
    }
    int isSubScreen = GetLoadingIndicatorScreen_020db9a8((Struct_020db264*)indicator);
    if (*(unsigned char*)(indicatorBytes + 0x51) == 0) {
        *(short*)(indicatorBytes + 0x6a) = *(short*)(indicatorBytes + 0x66);
        ShowLoadingIndicator_020db3f4((Struct_020db3f4*)indicator);
    } else {
        if (isSubScreen != *(unsigned char*)(indicatorBytes + 0x3c)) {
            SaveAndDisableVCounterInterrupt_020d8654();
            SetLoadingIndicatorBrightness_020db844((Struct_020db3f4_3*)indicator, *(unsigned char*)(indicatorBytes + 0x3c), *(short*)(indicatorBytes + 0x66), 0);
            short brightness = *(short*)(indicatorBytes + 0x6a);
            unsigned char isShown = *(unsigned char*)(indicatorBytes + 0x50);
            unsigned char isFadeWaitSkipped = *(unsigned char*)(indicatorBytes + 0x52);
            unsigned char isScreenBlanked = *(unsigned char*)(indicatorBytes + 0x53);
            unsigned char isMainScreenForced = *(unsigned char*)(indicatorBytes + 0x54);
            HideLoadingIndicator_020db894(indicator);
            *(short*)(indicatorBytes + 0x68) = 0;
            *(unsigned char*)(indicatorBytes + 0x3c) = isSubScreen;
            *(short*)(indicatorBytes + 0x6a) = *(short*)(indicatorBytes + 0x66) = brightness;
            SetLoadingIndicatorRequest_020db264(indicator, isShown, isFadeWaitSkipped, isScreenBlanked, isMainScreenForced);
            RestoreVCounterInterrupt_020d8694();
            return;
        }
        DrawLoadingIndicator_020db5ec((Struct_020db5ec_2*)indicator);
    }
    ForceUpdateAndApplyBrightness_020db814(indicator);
}
