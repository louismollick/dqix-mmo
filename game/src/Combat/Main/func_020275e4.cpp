#include <globaldefs.h>
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_02046708 func_02047528
#endif

extern "C" void* func_020d6c00(void);

struct GlobalFlags_02012de8;
extern "C" int func_02046708(struct GlobalFlags_02012de8* arg0, unsigned int arg1);

extern "C" int UploadMapNamePlate_02023330(void* subScreenDisplay, int isWaitingForVBlank);
extern "C" int func_020233b8(void* arg0, int arg1);

struct Struct_020275e4 {
    char unknown_0_[0x9c1];
    unsigned char mode_9c1_;      // 0x9c1
    char unknown_9c2_[0xbe4 - 0x9c2];
    int mapNameWidth_be4_;                // 0xbe4
    int mapNameScrollOffset_be8_;                 // 0xbe8
    short mapNameScrollState_bec_;               // 0xbec
    short mapNameScrollWaitCount_bee_;             // 0xbee
};

// USA: ScrollMapNamePlate_020275e4
extern "C" ARM void ScrollMapNamePlate_020275e4(struct Struct_020275e4* subScreenDisplay) {
    if (func_02046708((struct GlobalFlags_02012de8*)func_020d6c00(), 0x41)) {
        return;
    }

    int plateWidth = 0;
    if (subScreenDisplay->mode_9c1_ == 0) {
        plateWidth = 0x90;
    } else if (subScreenDisplay->mode_9c1_ == 1) {
        plateWidth = 0x98;
    }
    if (plateWidth == 0) {
        return;
    }
    if (plateWidth >= subScreenDisplay->mapNameWidth_be4_) {
        return;
    }
    if (GetBrightness(GetGameResources(), true)) {
        return;
    }

    switch (subScreenDisplay->mapNameScrollState_bec_) {
    case 0:
        subScreenDisplay->mapNameScrollWaitCount_bee_++;
        if (subScreenDisplay->mapNameScrollWaitCount_bee_ >= 0x10) {
            subScreenDisplay->mapNameScrollWaitCount_bee_ = 0;
            subScreenDisplay->mapNameScrollState_bec_ = 1;
        }
        return;
    case 1:
        subScreenDisplay->mapNameScrollOffset_be8_++;
        if (subScreenDisplay->mapNameWidth_be4_ < subScreenDisplay->mapNameScrollOffset_be8_) {
            subScreenDisplay->mapNameScrollOffset_be8_ = -plateWidth;
        }
        if (subScreenDisplay->mode_9c1_ == 0) {
            UploadMapNamePlate_02023330(subScreenDisplay, 0);
        } else {
            func_020233b8(subScreenDisplay, 0);
        }
        if (subScreenDisplay->mapNameScrollOffset_be8_ == 0) {
            subScreenDisplay->mapNameScrollState_bec_ = 2;
        }
        return;
    }
}
