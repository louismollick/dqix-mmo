#include <globaldefs.h>

struct Struct_0205ba2c;
extern "C" void InitMenuCursor_0205ba2c(struct Struct_0205ba2c*);

struct KeyMenuCursor_0205bef8 {
    char unknown_0_[0x30];
    int step_30_;
    short heldKey_34_;
    unsigned char isVerticalKeyHeld_36_;
    unsigned char isHorizontalKeyHeld_37_;
    unsigned char repeatTimer_38_;
    unsigned char repeatDelay_39_;
    unsigned char repeatInterval_3a_;
    unsigned char unknown_3b_;
    unsigned char hasColumnWrap_3c_;
    unsigned char hasRowWrap_3d_;
};

// USA: InitKeyMenuCursor_0205bef8
extern "C" ARM void InitKeyMenuCursor_0205bef8(struct KeyMenuCursor_0205bef8* cursor) {
    InitMenuCursor_0205ba2c((struct Struct_0205ba2c*)cursor);
    cursor->step_30_ = 0;
    cursor->heldKey_34_ = 0;
    cursor->isVerticalKeyHeld_36_ = 0;
    cursor->isHorizontalKeyHeld_37_ = 0;
    cursor->repeatTimer_38_ = 0;
    cursor->repeatDelay_39_ = 0x14;
    cursor->repeatInterval_3a_ = 0xa;
    cursor->hasColumnWrap_3c_ = 1;
    cursor->hasRowWrap_3d_ = 1;
}
