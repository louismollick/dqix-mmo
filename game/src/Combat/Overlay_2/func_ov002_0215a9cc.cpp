#include <globaldefs.h>

extern int gPartyTrickEntrySlots_ov002_0216c9c0;

// USA: SetSelectedSlotPartyTrick_ov002_0215a9cc
extern "C" ARM void SetSelectedSlotPartyTrick_ov002_0215a9cc(void* menu, int trick) {
#if defined(jpn)
    enum { Enum_ov002_0215a9cc_7168 = 0x1a00, Enum_ov002_0215a9cc_10 = 0xd2, Enum_ov002_0215a9cc_3196 = 0xb40 };
#else
    enum { Enum_ov002_0215a9cc_7168 = 0x1c00, Enum_ov002_0215a9cc_10 = 0xa, Enum_ov002_0215a9cc_3196 = 0xc7c };
#endif
    unsigned char* cursorBase = (unsigned char*)menu + Enum_ov002_0215a9cc_7168;
    short cursorIndex = *(short*)(cursorBase + Enum_ov002_0215a9cc_10);
    int slot = (&gPartyTrickEntrySlots_ov002_0216c9c0)[cursorIndex];
    unsigned char* slotBase = (unsigned char*)menu + slot + 0x1000;
    slotBase[Enum_ov002_0215a9cc_3196] = (unsigned char)trick;
}
