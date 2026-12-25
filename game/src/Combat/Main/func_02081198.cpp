#include <globaldefs.h>

struct MenuLayoutWindowEntryList_0207f0ac;

struct MenuLayoutWindowEntry_02081198_2 {
    char unknown_0_[0x12];
    unsigned char unknown_12_;
};

extern "C" struct MenuLayoutWindowEntry_02081198_2* FindMenuLayoutWindowEntry_0207f0ac(struct MenuLayoutWindowEntryList_0207f0ac* windowEntries, int windowId);

struct MenuLayout_02081198 {
    char unknown_0_[0xc];
};

// USA: SetMenuLayoutWindowTransparent_02081198
extern "C" ARM void SetMenuLayoutWindowTransparent_02081198(struct MenuLayout_02081198* menuLayout, int windowId, int isTransparent) {
    struct MenuLayoutWindowEntry_02081198_2* windowEntry = FindMenuLayoutWindowEntry_0207f0ac((struct MenuLayoutWindowEntryList_0207f0ac*)((char*)menuLayout + 0xc), windowId);
    if (windowEntry == NULL) {
        return;
    }
    if (isTransparent) {
        windowEntry->unknown_12_ = (windowEntry->unknown_12_ & ~0xf0) | 0x10;
    } else {
        windowEntry->unknown_12_ = windowEntry->unknown_12_ & ~0xf0;
    }
}
