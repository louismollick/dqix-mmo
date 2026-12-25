#include <globaldefs.h>

struct MenuLayoutWindowEntryList_0207f0ac;
struct MenuLayoutTextEntryList_0207f524;

struct MenuLayoutWindowEntry_02080cec_2 {
    short* pTextIds_0_;
    char unknown_4_[0x13 - 0x4];
    unsigned char textCount_13_;
};

struct MenuLayoutTextEntry_02080cec { char unknown_0_[0x13]; unsigned char textFormat_13_; };

extern "C" struct MenuLayoutWindowEntry_02080cec_2* FindMenuLayoutWindowEntry_0207f0ac(struct MenuLayoutWindowEntryList_0207f0ac* windowEntries, int windowId);
extern "C" struct MenuLayoutTextEntry_02080cec* FindMenuLayoutTextEntry_0207f6ac(struct MenuLayoutTextEntryList_0207f524* textEntries, int textId);

// USA: SetMenuLayoutWindowTextColor_02080cec
extern "C" ARM void SetMenuLayoutWindowTextColor_02080cec(void* menuLayout, int windowId, int color) {
    struct MenuLayoutWindowEntry_02080cec_2* windowEntry;
    unsigned char i;
    windowEntry = FindMenuLayoutWindowEntry_0207f0ac((struct MenuLayoutWindowEntryList_0207f0ac*)((char*)menuLayout + 0xc), windowId);
    if (windowEntry == NULL) return;
    for (i = 0; i < windowEntry->textCount_13_; i++) {
        struct MenuLayoutTextEntry_02080cec* textEntry = FindMenuLayoutTextEntry_0207f6ac((struct MenuLayoutTextEntryList_0207f524*)((char*)menuLayout + 4), windowEntry->pTextIds_0_[i]);
        if (textEntry != NULL) {
            textEntry->textFormat_13_ = (textEntry->textFormat_13_ & ~0xf0) | ((color & 0xf) << 4);
        }
    }
}
