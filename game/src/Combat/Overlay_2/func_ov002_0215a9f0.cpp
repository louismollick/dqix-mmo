#include <globaldefs.h>

extern int gPartyTrickEntrySlots_ov002_0216c9dc;

// USA: GetSelectedSlotPartyTrick_ov002_0215a9f0
extern "C" ARM signed char GetSelectedSlotPartyTrick_ov002_0215a9f0(void* menu) {
#if defined(jpn)
    enum { Enum_ov002_0215a9f0_7168 = 0x1a00, Enum_ov002_0215a9f0_10 = 0xd2, Enum_ov002_0215a9f0_7168_2 = 0x1b00, Enum_ov002_0215a9f0_124 = 0x40 };
#else
    enum { Enum_ov002_0215a9f0_7168 = 0x1c00, Enum_ov002_0215a9f0_10 = 0xa, Enum_ov002_0215a9f0_7168_2 = 0x1c00, Enum_ov002_0215a9f0_124 = 0x7c };
#endif
    unsigned char* cursorBase = (unsigned char*)menu + Enum_ov002_0215a9f0_7168;
    short cursorIndex = *(short*)(cursorBase + Enum_ov002_0215a9f0_10);
    int slot = (&gPartyTrickEntrySlots_ov002_0216c9dc)[cursorIndex];
    unsigned char* slotBase = (unsigned char*)menu + slot + Enum_ov002_0215a9f0_7168_2;
    return *(signed char*)(slotBase + Enum_ov002_0215a9f0_124);
}
