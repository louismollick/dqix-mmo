#include <globaldefs.h>

struct Struct_02081058 {
    char unknown_0_[0x2a];
    unsigned char flags_2a_;
    unsigned char wrapWidth_2b_;
    unsigned char lineHeight_2c_;
    char unknown_2d_[0x30 - 0x2d];
};

struct MenuLayoutTextEntryList_0207f524;

extern "C" struct Struct_02081058* FindMenuLayoutTextEntry_0207f6ac(struct MenuLayoutTextEntryList_0207f524*, int);

// USA: SetMenuLayoutTextWrap_02081058
extern "C" ARM void SetMenuLayoutTextWrap_02081058(void* menuLayout, int textId, int wrapWidth) {
    struct Struct_02081058* textEntry = FindMenuLayoutTextEntry_0207f6ac((struct MenuLayoutTextEntryList_0207f524*)((char*)menuLayout + 4), textId);
    if (textEntry == NULL) {
        return;
    }
    textEntry->wrapWidth_2b_ = (unsigned char)wrapWidth;
    textEntry->lineHeight_2c_ = 8;
    textEntry->flags_2a_ |= 0x20;
}
