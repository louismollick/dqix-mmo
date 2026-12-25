#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" unsigned int GetSubBG0ScreenBase(void);
extern "C" unsigned int GetSubBG2ScreenBase(void);

// USA: SetupItemInfoPanelSubScreenBGs_ov023_021dcc58
extern "C" ARM void SetupItemInfoPanelSubScreenBGs_ov023_021dcc58(void* panel) {
#if defined(jpn)
    if (*(signed char*)((char*)panel + 0x6f8) != 1) return;
#else
    if (*(signed char*)((char*)panel + 0x77c) != 1) return;
#endif

    unsigned short* bgControl = (unsigned short*)0x4001008;
    bgControl[0] = (bgControl[0] & 0x43) | 0xf00;
    bgControl[1] = (bgControl[1] & 0x43) | 0xe00;
    bgControl[0] = bgControl[0] & ~3;
    bgControl[1] = (bgControl[1] & ~3) | 1;
    bgControl[2] = (bgControl[2] & ~3) | 2;
    bgControl[3] = (bgControl[3] & ~3) | 3;
    *(unsigned int*)((char*)bgControl + 8) = 0;
    *(unsigned int*)((char*)bgControl + 0xc) = 0;

    memset((void*)GetSubBG0ScreenBase(), 0, 0x800);
    memset((void*)GetSubBG2ScreenBase(), 0, 0x800);

    unsigned int* displayControl = (unsigned int*)0x4001000;
    *displayControl = (*displayControl & ~0x1f00) | 0x1300;
}
