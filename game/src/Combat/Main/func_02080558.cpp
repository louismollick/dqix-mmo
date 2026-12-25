#include <globaldefs.h>

extern "C" void ClearMenuLayoutWindowHighlights_020804fc(void* menuLayout, int windowId);
extern "C" void OpenMenuLayoutWindow_020813ec(void* menuLayout, int windowId);

struct MenuLayoutWindowEntryList_0207f0ac;
struct MenuLayoutWindowEntry_02080558 {
    short* pTextIds_0_;
    char unknown_4_[0x13 - 4];
    unsigned char textCount_13_;
};
extern "C" MenuLayoutWindowEntry_02080558* FindMenuLayoutWindowEntry_0207f0ac(MenuLayoutWindowEntryList_0207f0ac* windowEntries, int windowId);

struct MenuLayoutTextEntryList_0207f524;
struct MenuLayoutTextEntry_02080558_2 {
    char unknown_0_[4];
    short textId_4_;
    char unknown_6_[0x2a - 6];
    unsigned char flags_2a_;
};
extern "C" MenuLayoutTextEntry_02080558_2* FindMenuLayoutTextEntry_0207f6ac(MenuLayoutTextEntryList_0207f524* textEntries, int textId);

// USA: HighlightMenuLayoutText_02080558
extern "C" ARM void HighlightMenuLayoutText_02080558(void* menuLayout, int windowId, int textId, int isExclusive, unsigned char isRedrawn) {
    if (isExclusive) {
        ClearMenuLayoutWindowHighlights_020804fc(menuLayout, windowId);
    }
    MenuLayoutWindowEntry_02080558* windowEntry = FindMenuLayoutWindowEntry_0207f0ac((MenuLayoutWindowEntryList_0207f0ac*)((char*)menuLayout + 0xc), windowId);
    if (windowEntry != 0) {
        for (unsigned char i = 0; i < windowEntry->textCount_13_; i++) {
            short entryTextId = windowEntry->pTextIds_0_[i];
            MenuLayoutTextEntry_02080558_2* textEntry = FindMenuLayoutTextEntry_0207f6ac((MenuLayoutTextEntryList_0207f524*)((char*)menuLayout + 4), entryTextId);
            if (textEntry != 0) {
                if (textEntry->textId_4_ == textId) {
                    textEntry->flags_2a_ = textEntry->flags_2a_ | 4;
                    goto end;
                }
            }
        }
    }
end:
    if (isRedrawn == 0) return;
    OpenMenuLayoutWindow_020813ec(menuLayout, windowId);
}
