#pragma once

#include <globaldefs.h>

struct BGLayer_02020cb8;
struct TextWindow_0207f7f0_2 {
    TextWindow_0207f7f0_2* pPreviousTextWindow_0_;
    BGLayer_02020cb8* pBGLayer_4_;
    unsigned char unknown_8_[0xd8];
};

struct MenuLayout_0207f7f0 {
    int pStringList_0_;
    unsigned char textEntries_4_[8];
    unsigned char windowEntries_c_[8];
    int pAllocator_14_;
    int pTextBuffer_18_;
    int pacLoadTaskId_1c_;
#if !defined(jpn)
    int loadTaskIds_20_[3];
#endif
    BGLayer_02020cb8* pBGLayers_2c_;
    TextWindow_0207f7f0_2* pWindows_30_;
    short cursorMarkOffset_34_;
    short cursorTextId_36_;
    unsigned char bgLayerCount_38_;
    unsigned char windowCount_39_;
    unsigned char windowBGIndex_3a_;
    unsigned char pageArrowWidth_3b_;
    unsigned char pageArrowHeight_3c_;
};

extern "C" void ResetMenuLayout_0207f84c(MenuLayout_0207f7f0*);
extern "C" void SetMenuLayoutWindowArray_0207f7f0(MenuLayout_0207f7f0*, TextWindow_0207f7f0_2*, int);

extern "C" void CancelMenuLayout_0207f8bc(MenuLayout_0207f7f0*);
