#include <globaldefs.h>

extern short gPartyTrickListOrder_020e87c0[];

// USA: FindPartyTrickListId_0206e3e8
extern "C" ARM short FindPartyTrickListId_0206e3e8(int flagManager, int trick) {
    short listId = 0;
    short* entry = gPartyTrickListOrder_020e87c0;
    int i;
    for (i = 0; i < 0x20; i++, entry++) {
        if (*entry == trick) {
            listId = (short)i;
            break;
        }
    }
    return listId;
}
