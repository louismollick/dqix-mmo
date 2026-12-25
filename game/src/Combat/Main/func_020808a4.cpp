#include <globaldefs.h>

struct MenuLayoutWindowEntry_0207f0ac_2;
struct MenuLayoutWindowEntryList_0207f0ac;
extern "C" struct MenuLayoutWindowEntry_0207f0ac_2* FindMenuLayoutWindowEntry_0207f0ac(struct MenuLayoutWindowEntryList_0207f0ac*, int);

// USA: SetMenuLayoutWindowSize_020808a4
extern "C" ARM void SetMenuLayoutWindowSize_020808a4(void* menuLayout, int windowId, int width, int height) {
    struct MenuLayoutWindowEntry_0207f0ac_2* windowEntry = FindMenuLayoutWindowEntry_0207f0ac((struct MenuLayoutWindowEntryList_0207f0ac*)((char*)menuLayout + 0xc), windowId);
    if (windowEntry != NULL) {
        *(short*)((char*)windowEntry + 0xe) = width;
        *(short*)((char*)windowEntry + 0x10) = height;
    }
}
