#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov025_021dafd0_1096 = 0x488 };
#else
enum { Enum_ov025_021dafd0_1096 = 0x448 };
#endif

// USA: FindPartyMemberPanel_ov025_021dafd0
extern "C" ARM void* FindPartyMemberPanel_ov025_021dafd0(char* battleUI, int memberIndex) {
    int isPartyMemberIndex;
    if (memberIndex < 0) goto zero;
    if (memberIndex <= 3) { isPartyMemberIndex = 1; goto check; }
zero:
    isPartyMemberIndex = 0;
check:
    if (isPartyMemberIndex == 0) goto fail;
    for (int i = 0; i < 4; i++) {
        int panelMemberIndex = *(int*)(battleUI + i * Enum_ov025_021dafd0_1096 + 0x9a4);
        if (memberIndex == panelMemberIndex) {
            return battleUI + 0x958 + i * Enum_ov025_021dafd0_1096;
        }
    }
fail:
    return NULL;
}
