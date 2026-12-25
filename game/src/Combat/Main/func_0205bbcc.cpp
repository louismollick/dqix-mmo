#include <globaldefs.h>

struct Struct_0205ba2c;
extern "C" void InitMenuCursor_0205ba2c(struct Struct_0205ba2c*);

struct Struct_0205bbcc {
    char unknown_0_[0x30];
    int touchedIndex_30_;
    int entryCount_34_;
    short originX_38_;
    short originY_3a_;
    int pEntryXs_3c_;
    int pEntryYs_40_;
    int pEntryWidths_44_;
    int pEntryHeights_48_;
    unsigned char isTouchedAgain_4c_;
    unsigned char unknown_4d_;
    unsigned char isTouched_4e_;
};

// USA: InitTouchMenuCursor_0205bbcc
extern "C" ARM void InitTouchMenuCursor_0205bbcc(struct Struct_0205bbcc* cursor) {
    InitMenuCursor_0205ba2c((struct Struct_0205ba2c*)cursor);
    cursor->touchedIndex_30_ = -1;
    cursor->entryCount_34_ = 0;
    cursor->originX_38_ = 0;
    cursor->originY_3a_ = 0;
    cursor->pEntryXs_3c_ = 0;
    cursor->pEntryYs_40_ = 0;
    cursor->pEntryWidths_44_ = 0;
    cursor->pEntryHeights_48_ = 0;
    cursor->isTouchedAgain_4c_ = 0;
    cursor->unknown_4d_ = 0;
    cursor->isTouched_4e_ = 0;
}
