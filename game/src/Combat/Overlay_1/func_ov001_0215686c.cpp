#include <globaldefs.h>
#include "Resource/GameResources.h"
#include "Resource/Brightness.h"
#include "NitroSDK/BGBases.h"
#include "NitroSDK/Cache.h"
#include "NitroSDK/LoadToVRAM.h"
#include "std_library_functions.h"
#include "Combat/MapDisplay.h"
#include "Graphics/BGLayer.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif


struct Struct_ov001_0215686c {
    char unknown_0_[0xd2];
    short questNumber_d2_;
};

struct Struct_ov001_0215686c_2 {
    char unknown_0_[0xa];
    unsigned short state_a_;
    char unknown_c_[0x16 - 0xc];
    unsigned short eventId_16_;
    char unknown_18_[0x50 - 0x18];
    unsigned short flags_50_;
#if defined(jpn)
    char unknown_52_[0xcb - 0x52];
#else
    char unknown1_52_[0xcf - 0x52];
#endif
    unsigned char unknown_cf_;
    char unknown_d0_[0x104 - 0xd0];
    unsigned char isMapDisplaySuspended_104_;
    char unknown_105_[4];
    unsigned char isSubBrightnessRestored_109_;
    char unknown_10a_[0x120 - 0x10a];
    Struct_ov001_0215686c* pQuestDisplay_120_;
};

struct Struct_ov001_0215686c_3 {
#if defined(jpn)
    char unknown_0_[0x524];
#else
    char unknown1_0_[0x734];
#endif
    Struct_ov001_0215686c_2* pEventTask_734_;
};

struct Struct_ov001_0215686c_4 {
    char unknown_0_[0x2c];
    unsigned char* pPaletteFile_2c_;
};

extern "C" int ReadBrightnessRegister_020c39c8(volatile unsigned short* reg);
extern "C" void* func_0202ae18(void);
extern "C" void* func_020d6c00(void);
extern "C" void SetGlobalFlags_020466e4(unsigned int* globalFlags, unsigned int mask);
extern "C" void SuspendMapDisplay_020dc2bc();

static inline unsigned int inline_ov001_0215686c(Struct_ov001_0215686c_2* arg0) {
    return arg0->state_a_;
}

// USA: ReplaceMapWithBlankScreen_ov001_0215686c
extern "C" ARM void ReplaceMapWithBlankScreen_ov001_0215686c(void) {
    struct BGLayer_02020cb8 bgLayer;
    char solidTile[0x20];

    int isMainScreenOnTop = (*(unsigned short*)0x4000304 & 0x8000) >> 15;
    int isSubScreenOnTop = 1;
    if (isMainScreenOnTop == 1) {
        isSubScreenOnTop = 0;
    }

    GameResources* gameResources = GetGameResources();
    int brightness = GetBrightness((GameResources*)gameResources, true);
    if (isSubScreenOnTop == 0) {
        brightness = ReadBrightnessRegister_020c39c8((volatile unsigned short*)0x0400006c);
    }

    if (brightness != -0x10 && brightness != 0x10) {
        return;
    }
    if (isSubScreenOnTop == 0) {
        return;
    }

    Struct_ov001_0215686c_2* eventTask = ((struct Struct_ov001_0215686c_3*)((char*)gameResources + 0x3000))->pEventTask_734_;
    Struct_ov001_0215686c* questDisplay = eventTask->pQuestDisplay_120_;
    func_0202ae18();

    if (!(eventTask->flags_50_ & 0x20)) {
        if (TestFlags00(gameResources, 0x1000) == 0) {
            goto cont;
        }
    }
    if (eventTask->flags_50_ & 0x100) {
        goto cont;
    }
    if ((eventTask->flags_50_ & 2) && questDisplay != 0) {
        if (questDisplay->questNumber_d2_ < 0) {
            goto cont;
        }
    }
    if (eventTask->state_a_ != 5) {
        return;
    }
cont:
    if (eventTask->eventId_16_ == 0xc69a || eventTask->eventId_16_ == 0xc9e1) {
        return;
    }
    if (eventTask->eventId_16_ == 1 && eventTask->unknown_cf_ == 2) {
        if (eventTask->isSubBrightnessRestored_109_ != 0) {
            return;
        }
    }

    SetGlobalFlags_020466e4((unsigned int*)func_020d6c00(), 1);
    SuspendMapDisplay_020dc2bc();

    volatile unsigned int* subDisplayControl = (volatile unsigned int*)0x4001000;
    volatile unsigned short* subDisplayRegisters = (volatile unsigned short*)0x4001000;
    *subDisplayControl = (*subDisplayControl & ~0x1f00) | 0x1800;
    subDisplayRegisters[7] = (subDisplayRegisters[7] & 0x43) | 0xd00;
    subDisplayRegisters[4] = subDisplayRegisters[4] & ~3;
    subDisplayRegisters[5] = (subDisplayRegisters[5] & ~3) | 2;
    subDisplayRegisters[6] = (subDisplayRegisters[6] & ~3) | 3;
    subDisplayRegisters[7] = (subDisplayRegisters[7] & ~3) | 1;
    subDisplayControl[4] = 0;
    subDisplayControl[5] = 0;
    subDisplayControl[6] = 0;
    subDisplayControl[7] = 0;
    subDisplayRegisters[0x28] = 0;

    ((BGLayer*)(&bgLayer))->Reset();
    bgLayer.isSubScreen_1c_0_ = 3;

    unsigned char* paletteFile = ((struct Struct_ov001_0215686c_4*)gameResources)->pPaletteFile_2c_;
    CleanInvalidateCacheRange((const void*)(paletteFile + 0xc), 0x20);
    LoadToSubBGStandardPalette(paletteFile + 0xc, 0, 0x20);
    CleanCacheRange(paletteFile + 0xc, 0x20);

    memset(solidTile, 0xff, 0x20);
    if (brightness == -0x10) {
        memset(solidTile, 0x11, 0x20);
    }
    CleanInvalidateCacheRange((const void*)(solidTile), 0x20);
    LoadToSubBG3CharacterData(solidTile, 0x6000, 0x20);
    CleanCacheRange(solidTile, 0x20);

    unsigned short* screenEntry = (unsigned short*)GetSubBG3ScreenBase();
    for (unsigned short i = 0; i < 0x300; i++) {
        *screenEntry++ = 0x300;
    }

    eventTask->isMapDisplaySuspended_104_ = 1;

    unsigned int eventState;
    int isQuestDisplayEmpty = (questDisplay == 0 || (questDisplay != 0 && questDisplay->questNumber_d2_ < 0)) ? 1 : 0;
    eventState = inline_ov001_0215686c(eventTask);
    if (eventState >= 3 && isQuestDisplayEmpty != 0) {
        SetSubBrightness(gameResources, 0, 0);
        eventTask->isSubBrightnessRestored_109_ = 1;
    }
}
