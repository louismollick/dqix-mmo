#include <globaldefs.h>
#include "Combat/MenuNodeChain.h"

struct Struct_0207f510;
struct Struct_0207ef60;
extern "C" void ResetMenuLayoutTextEntries_0207f510(Struct_0207f510*);
extern "C" void ResetMenuLayoutWindowEntries_0207ef60(Struct_0207ef60*);

// USA: ResetMenuLayout_0207f84c
extern "C" ARM void ResetMenuLayout_0207f84c(MenuLayout_0207f7f0* menuLayout) {
    menuLayout->pStringList_0_ = 0;
    ResetMenuLayoutTextEntries_0207f510((Struct_0207f510*)menuLayout->textEntries_4_);
    ResetMenuLayoutWindowEntries_0207ef60((Struct_0207ef60*)menuLayout->windowEntries_c_);
    menuLayout->pAllocator_14_ = 0;
    menuLayout->pTextBuffer_18_ = 0;
#if defined(jpn)
    menuLayout->pacLoadTaskId_1c_ = -1;
#else
    menuLayout->loadTaskIds_20_[0] = menuLayout->loadTaskIds_20_[1] = menuLayout->loadTaskIds_20_[2] = menuLayout->pacLoadTaskId_1c_ = -1;
#endif
    menuLayout->pBGLayers_2c_ = 0;
    menuLayout->pWindows_30_ = 0;
    menuLayout->cursorMarkOffset_34_ = 8;
    menuLayout->cursorTextId_36_ = -1;
    menuLayout->bgLayerCount_38_ = 0;
    menuLayout->windowCount_39_ = 0;
    menuLayout->windowBGIndex_3a_ = 0;
    menuLayout->pageArrowWidth_3b_ = 0x10;
    menuLayout->pageArrowHeight_3c_ = 0x10;
}
