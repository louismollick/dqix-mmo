#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov000_021815c8_7531 = 0x1fa3 };
#else
enum { Enum_ov000_021815c8_7531 = 0x1d6b };
#endif

// USA: GetPartyOrderEntryAtMemberListRow_ov000_021815c8
extern "C" ARM int GetPartyOrderEntryAtMemberListRow_ov000_021815c8(void* battleUI) {
    signed char memberListRow = *((signed char*)battleUI + Enum_ov000_021815c8_7531);
    if (memberListRow < 0) return -1;
    return *((signed char*)battleUI + memberListRow + 0x70);
}
