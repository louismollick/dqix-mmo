#include <globaldefs.h>
#include "Graphics/BGLayer.h"

extern "C" int IsTextWindowOpen_0204c7e0(unsigned char* textWindow);
struct Struct_0204aa28;

struct Struct_02081e18 {
    char unknown_0_[0x1c];
    unsigned char isSubScreen_1c_0_ : 4;
    unsigned char bgIndex_1c_4_ : 4;
};

struct Struct_02081e18_2 {
    char unknown_0_[4];
    Struct_02081e18* pBGLayer_4_;
    char unknown_8_[0xa0 - 8];
    unsigned int characterDataOffset_a0_;
    unsigned int characterDataSize_a4_;
    char unknown_a8_[0xe0 - 0xa8];
};

struct Struct_020813ec {
#if defined(jpn)
    char unknown_0_[0x20];
#else
    char unknown1_0_[0x2c];
#endif
    int pBGLayers_2c_;
    Struct_02081e18_2* pWindows_30_;
    char unknown_34_[5];
    unsigned char windowCount_39_;
};

extern "C" ARM unsigned int FindNextCharacterDataOffset_02081e18(Struct_020813ec* menuLayout, int bgIndex) {
    if (menuLayout->pBGLayers_2c_ == 0 || menuLayout->pWindows_30_ == 0) return 0;
    Struct_02081e18_2* window;
    int i;
    for (i = (int)menuLayout->windowCount_39_ - 1; i >= 0; i--) {
        window = &menuLayout->pWindows_30_[i];
        if (IsTextWindowOpen_0204c7e0(reinterpret_cast<unsigned char*>(window)) && window->pBGLayer_4_) {
            Struct_02081e18* bgLayer = window->pBGLayer_4_;
            if (bgIndex == bgLayer->bgIndex_1c_4_) {
                return window->characterDataOffset_a0_ + window->characterDataSize_a4_;
            }
        }
    }
    return ((BGLayer::CharacterData*)(reinterpret_cast<Struct_0204aa28*>(menuLayout->pWindows_30_->pBGLayer_4_)))->GetEndVRAMOffset();
}
