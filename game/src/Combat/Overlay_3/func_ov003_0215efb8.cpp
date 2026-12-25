#include <globaldefs.h>

struct Struct_ov003_0215efb8 {
    int pSelectedKey_0_;
    int pKeyList_4_;
    int pText_8_;
    int textWidthLimit_c_;
    int textBufferSize_10_;
    int textLengthLimit_14_;
    int repeatTimer_18_;
    unsigned short repeatedKey_1c_;
    unsigned char activeLayout_1e_;
    unsigned char font_1f_;
    unsigned char isShiftOn_20_;
    unsigned char isVerticalWrapEnabled_21_;
    unsigned char isLButtonEnabled_22_;
    unsigned char isBButtonDeleteEnabled_23_;
    unsigned char isKeyRepeatEnabled_24_;
};

// USA: InitKeyboard_ov003_0215efb8
extern "C" ARM void InitKeyboard_ov003_0215efb8(Struct_ov003_0215efb8* keyboard) {
    keyboard->pSelectedKey_0_ = 0;
    keyboard->pKeyList_4_ = 0;
    keyboard->pText_8_ = 0;
    keyboard->textWidthLimit_c_ = 0;
    keyboard->textBufferSize_10_ = 0;
    keyboard->textLengthLimit_14_ = 0;
    keyboard->repeatTimer_18_ = 0;
    keyboard->repeatedKey_1c_ = 0;
    keyboard->activeLayout_1e_ = 1;
    keyboard->font_1f_ = 0;
    keyboard->isShiftOn_20_ = 0;
    keyboard->isVerticalWrapEnabled_21_ = 1;
    keyboard->isLButtonEnabled_22_ = 0;
    keyboard->isBButtonDeleteEnabled_23_ = 1;
    keyboard->isKeyRepeatEnabled_24_ = 1;
}
