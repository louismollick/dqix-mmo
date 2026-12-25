#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" void RemoveLoadTask_ov023_021db2e4(volatile int* loadTaskId);
extern "C" unsigned int GetSubBG0ScreenBase(void);
extern "C" unsigned int GetMainBG2ScreenBase(void);

struct Struct_ov023_021dcba4 {
    char unknown1_0_[0x70];

    short unknown_70_;
    short requestedItemId_72_;
    unsigned short flags_74_;
    char unknown_76_[0x7c - 0x76];
    signed char unknown_7c_;
};

// USA: RequestItemInfoPanelItem_ov023_021dcba4
extern "C" ARM void RequestItemInfoPanelItem_ov023_021dcba4(void* panel, short itemId) {
 enum {Enum_ov023_021dcba4_1844=0x734, Enum_ov023_021dcba4_1848=0x738, Enum_ov023_021dcba4_1876=0x754, Enum_ov023_021dcba4_1904=0x770, Enum_ov023_021dcba4_1906=0x772, Enum_ov023_021dcba4_1908=0x774, Enum_ov023_021dcba4_1910=0x776, Enum_ov023_021dcba4_1916=0x77c, Enum_ov023_021dcba4_1792=0x700};
    if (*((unsigned char*)panel + Enum_ov023_021dcba4_1910) == 0) {
        ((struct Struct_ov023_021dcba4*)((char*)panel + Enum_ov023_021dcba4_1792))->requestedItemId_72_ = itemId;
        return;
    }

    if ((((struct Struct_ov023_021dcba4*)((char*)panel + Enum_ov023_021dcba4_1792))->flags_74_ & 4) == 0) {
        return;
    }

    RemoveLoadTask_ov023_021db2e4((volatile int*)((char*)panel + Enum_ov023_021dcba4_1844));
    for (int i = 0; i < 7; i++) {
        RemoveLoadTask_ov023_021db2e4((volatile int*)((char*)panel + Enum_ov023_021dcba4_1848 + i * 4));
    }

    *(short*)((char*)panel + Enum_ov023_021dcba4_1904) = itemId;
    *(short*)((char*)panel + Enum_ov023_021dcba4_1906) = *(short*)((char*)panel + Enum_ov023_021dcba4_1904);
    *(int*)((char*)panel + Enum_ov023_021dcba4_1876) = 0;
    *(unsigned short*)((char*)panel + Enum_ov023_021dcba4_1908) |= 9;

    if (*(signed char*)((char*)panel + Enum_ov023_021dcba4_1916) == 1) {
        memset((void*)GetSubBG0ScreenBase(), 0, 0x800);
    } else {
        memset((void*)GetMainBG2ScreenBase(), 0, 0x800);
    }
}
