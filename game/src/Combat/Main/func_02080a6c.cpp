#include <globaldefs.h>

struct MenuLayoutWindowEntryList_0207f0ac;
struct MenuLayoutTextEntryList_0207f524;
extern "C" void* FindMenuLayoutWindowEntry_0207f0ac(struct MenuLayoutWindowEntryList_0207f0ac* windowEntries, int windowId);
extern "C" void* FindMenuLayoutTextEntry_0207f6ac(struct MenuLayoutTextEntryList_0207f524* textEntries, int textId);

struct MenuLayoutWindowEntry_02080a6c {
    short* pTextIds_0_;
    char unknown_4_[0xa - 4];
    short tileX_a_;
    short tileY_c_;
    char unknown_e_[0x13 - 0xe];
    unsigned char textCount_13_;
};

struct MenuLayoutTextEntry_02080a6c_2 {
    char unknown_0_[6];
    short x_6_;
    short y_8_;
    short width_a_;
    short height_c_;
};

// USA: GetMenuLayoutTextRect_02080a6c
extern "C" ARM void GetMenuLayoutTextRect_02080a6c(void* menuLayout, int windowId, short textId, short* outX, short* outY, short* outWidth, short* outHeight) {
    struct MenuLayoutWindowEntry_02080a6c* windowEntry = (struct MenuLayoutWindowEntry_02080a6c*)FindMenuLayoutWindowEntry_0207f0ac((struct MenuLayoutWindowEntryList_0207f0ac*)((char*)menuLayout + 0xc), windowId);
    if (!windowEntry) {
        return;
    }
    *outX = (short)(windowEntry->tileX_a_ << 3);
    *outY = (short)(windowEntry->tileY_c_ << 3);
    unsigned char i;
    for (i = 0; i < windowEntry->textCount_13_; i++) {
        if (windowEntry->pTextIds_0_[i] == textId) {
            struct MenuLayoutTextEntry_02080a6c_2* textEntry = (struct MenuLayoutTextEntry_02080a6c_2*)FindMenuLayoutTextEntry_0207f6ac((struct MenuLayoutTextEntryList_0207f524*)((char*)menuLayout + 4), textId);
            if (!textEntry) {
                return;
            }
            *outX = *outX + textEntry->x_6_;
            *outY = *outY + textEntry->y_8_;
            *outWidth = textEntry->width_a_;
            *outHeight = textEntry->height_c_;
            return;
        }
    }
}
