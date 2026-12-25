#include <globaldefs.h>

struct MenuLayoutWindowEntry_0207f0ac_2;
struct MenuLayoutWindowEntryList_0207f0ac;
extern "C" struct MenuLayoutWindowEntry_0207f0ac_2* FindMenuLayoutWindowEntry_0207f0ac(struct MenuLayoutWindowEntryList_0207f0ac*, int);

// USA: SetMenuLayoutWindowPosition_020807fc
extern "C" ARM void SetMenuLayoutWindowPosition_020807fc(void* menuLayout, int windowId, int x, int y) {
    struct MenuLayoutWindowEntry_0207f0ac_2* windowEntry = FindMenuLayoutWindowEntry_0207f0ac((struct MenuLayoutWindowEntryList_0207f0ac*)((char*)menuLayout + 0xc), windowId);
    if (windowEntry != NULL) {
        *(short*)((char*)windowEntry + 0xa) = x >> 3;
        *(short*)((char*)windowEntry + 0xc) = y >> 3;
    }
}
