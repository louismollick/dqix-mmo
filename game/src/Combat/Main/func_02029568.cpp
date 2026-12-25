#include <globaldefs.h>
#include "Graphics/GlyphMetrics.h"

struct TextMenu_02029568 {
    int entryType_0_;
    char unknown_4_[0x3c];
    int cursorKeyMode_40_;
    void* pFirstEntry_44_;
    int pParentMenu_48_;
    int pageStep_4c_;
    short x_50_;
    short y_52_;
    short width_54_;
    short height_56_;
    short transitionHeight_58_;
    unsigned short entryCount_5a_;
    short firstSelectableIndex_5c_;
    short lastSelectableIndex_5e_;
    short cursorIndex_60_;
    unsigned short visibleRowCount_62_;
    short firstVisibleIndex_64_;
    short lastVisibleIndex_66_;
    short repeatDelay_68_;
    short repeatTimer_6a_;
    unsigned char state_6c_;
    unsigned char flags_6d_;
    unsigned char isConfirmed_6e_;
    unsigned char isCursorKeyHeld_6f_;
    unsigned char isPagingEnabled_70_;
    unsigned char isTouching_71_;
    unsigned char isTouchEnabled_72_;
    unsigned char isTouchingList_73_;
    unsigned char isTouchingScrollBar_74_;
    char unknown_75_[3];
    int callbacks_78_[2];
};

extern "C" void InitTextMenuEntry_0202949c(char* entry);

// USA: InitTextMenu_02029568
extern "C" ARM void InitTextMenu_02029568(struct TextMenu_02029568* menu) {
    InitTextMenuEntry_0202949c((char*)menu);
    menu->entryType_0_ = 1;
    menu->x_50_ = 0;
    menu->y_52_ = 0;
    menu->width_54_ = 0;
    menu->height_56_ = 0;
    menu->transitionHeight_58_ = 0;
    menu->state_6c_ = 1;
    menu->entryCount_5a_ = 0;
    menu->firstSelectableIndex_5c_ = -1;
    menu->lastSelectableIndex_5e_ = -1;
    menu->cursorIndex_60_ = -1;
    menu->flags_6d_ = 0;
    menu->isConfirmed_6e_ = 0;
    menu->pFirstEntry_44_ = 0;
    menu->pParentMenu_48_ = 0;
    menu->visibleRowCount_62_ = 10;
    menu->firstVisibleIndex_64_ = 0;
    menu->lastVisibleIndex_66_ = (short)(menu->visibleRowCount_62_ + menu->firstVisibleIndex_64_);
    menu->isCursorKeyHeld_6f_ = 0;
    menu->repeatTimer_6a_ = 0;
    menu->repeatDelay_68_ = 0;
    data_020ef74c.unknown_0_ = 0x7d40;
    menu->isTouching_71_ = 0;
    menu->isTouchEnabled_72_ = 0;
    menu->isTouchingList_73_ = 0;
    menu->isTouchingScrollBar_74_ = 0;
    menu->cursorKeyMode_40_ = 0;
    menu->isPagingEnabled_70_ = 0;
    menu->pageStep_4c_ = 8;
    for (int i = 0; i < 2; i++) {
        menu->callbacks_78_[i] = 0;
    }
}
