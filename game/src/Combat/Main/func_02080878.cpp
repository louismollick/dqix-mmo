#include <globaldefs.h>

struct MenuLayoutWindowEntry_0207f0ac_2;
struct MenuLayoutWindowEntryList_0207f0ac;
extern "C" struct MenuLayoutWindowEntry_0207f0ac_2* FindMenuLayoutWindowEntry_0207f0ac(struct MenuLayoutWindowEntryList_0207f0ac*, int);

// USA: GetMenuLayoutWindowSize_02080878
extern "C" ARM void GetMenuLayoutWindowSize_02080878(void* menuLayout, int windowId, short* outWidth, short* outHeight) {
    struct MenuLayoutWindowEntry_0207f0ac_2* windowEntry = FindMenuLayoutWindowEntry_0207f0ac((struct MenuLayoutWindowEntryList_0207f0ac*)((char*)menuLayout + 0xc), windowId);
    if (windowEntry != NULL) {
        *outWidth = *(short*)((char*)windowEntry + 0xe);
        *outHeight = *(short*)((char*)windowEntry + 0x10);
    }
}
