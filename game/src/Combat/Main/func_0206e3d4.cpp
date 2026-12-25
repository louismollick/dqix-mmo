#include <globaldefs.h>

extern short gPartyTrickListOrder_020e87c0[];

// USA: GetPartyTrickByListId_0206e3d4
extern "C" ARM short GetPartyTrickByListId_0206e3d4(int flagManager, int listId) {
    return gPartyTrickListOrder_020e87c0[listId];
}
