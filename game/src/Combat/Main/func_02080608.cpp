#include <globaldefs.h>

struct MenuLayoutWindowEntryList_0207f0ac;
struct MenuLayoutTextEntryList_0207f524;

struct MenuLayoutWindowEntry_02080608 {
    short* pTextIds_0_;
    char unknown_4_[0x13 - 0x4];
    unsigned char textCount_13_;
};

extern "C" struct MenuLayoutWindowEntry_02080608* FindMenuLayoutWindowEntry_0207f0ac(struct MenuLayoutWindowEntryList_0207f0ac* windowEntries, int windowId);
extern "C" void SetMenuLayoutTextEntryFlags_0207f7ac(struct MenuLayoutTextEntryList_0207f524* textEntries, int textId, int flags);

// USA: SetMenuLayoutWindowTextsUnselectable_02080608
extern "C" ARM void SetMenuLayoutWindowTextsUnselectable_02080608(void* menuLayout, int windowId) {
    struct MenuLayoutWindowEntry_02080608* windowEntry;
    unsigned char i;
    windowEntry = FindMenuLayoutWindowEntry_0207f0ac((struct MenuLayoutWindowEntryList_0207f0ac*)((char*)menuLayout + 0xc), windowId);
    if (windowEntry == NULL) return;
    for (i = 0; i < windowEntry->textCount_13_; i++) {
        SetMenuLayoutTextEntryFlags_0207f7ac((struct MenuLayoutTextEntryList_0207f524*)((char*)menuLayout + 4), windowEntry->pTextIds_0_[i], 2);
    }
}
