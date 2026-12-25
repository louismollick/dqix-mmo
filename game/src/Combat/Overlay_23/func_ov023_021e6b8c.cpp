#include <globaldefs.h>
#include "NitroSDK/Cache.h"

struct Canvas_020200c0_4 {
    int pCharacterData_0_;
    int pRects_4_;
    unsigned char rectCount_8_;
};
struct Struct_ov023_021e6b8c {
    int characterOffset_0_;
    short x_4_;
    short y_6_;
    short width_8_;
    short height_a_;
};
struct Struct_ov023_021e6b8c_2 {
    unsigned int unknown_0_;
    unsigned short word2_4_;
};
struct Struct_ov023_021e6b8c_3 {
    void* unknown_0_;
    Struct_ov023_021e6b8c_2* pAttributes_4_;
};
struct Struct_ov023_021e6b8c_4 : Struct_ov023_021e6b8c_3 {
    unsigned char unknown_8_[0x20];
};
struct Struct_ov023_021e6b8c_5 {
    short unknown_0_;
    short unknown_2_;
    const char* pLabel_4_;
    const char* pShiftedLabel_8_;
    unsigned char unknown_c_;
    unsigned char keyAction_d_;
    unsigned char sizeType_e_;
};
struct Struct_ov023_021e6b8c_6 {
    Struct_ov023_021e6b8c_5* pSelectedKey_0_;
    unsigned char unknown_4_[0x1a];
    unsigned char activeLayout_1e_;
    unsigned char unknown_1f_;
    unsigned char isShiftOn_20_;
};
struct Struct_ov023_021e6b8c_7 {
    Struct_ov023_021e6b8c_6* pKeyboard_0_;
    unsigned char unknown_4_[0x1364 - 4];
    Struct_ov023_021e6b8c_4* pMetatiles_1364_;
    unsigned char unknown_1368_[8];
    unsigned char step_1370_;
    unsigned char activeWindowId_1371_;
    unsigned char unknown_1372_[10];
    void* pCharacterData_137c_;
};
extern "C" void InitCanvas_0205b20c(Canvas_020200c0_4*);
extern "C" void SetCanvasCharacterData_0205b220(void*, int);
extern "C" void SetCanvasRects_0205b228(void*, int, unsigned char);
extern "C" {
void GetButtonSize_ov003_0215ec68(int, short*, short*);
void BuildCanvasRectsFromMetatile_0205b890(Struct_ov023_021e6b8c*, int, Struct_ov023_021e6b8c_4*);
void* memcpy(void*, const void*, unsigned int);
int func_020420e8(const char*, int);
void FillCanvasRect_0205b734(void*, short, short, short, short, short);
int DrawCanvasText_0205b234(void*, short, short, const char*, unsigned char, unsigned char);
void LoadToMainObjVRAM(const void*, unsigned int, unsigned int);
}

// USA: DrawSelectedKeyLabel_ov023_021e6b8c
extern "C" ARM void DrawSelectedKeyLabel_ov023_021e6b8c(Struct_ov023_021e6b8c_7* profileMenu) {
    unsigned short characterOffset;
    Struct_ov023_021e6b8c_5* selectedKey;
    int characterDataSize;
    if (profileMenu->activeWindowId_1371_ != 14 || profileMenu->step_1370_ <= 1 || profileMenu->step_1370_ >= 10) return;
    selectedKey = profileMenu->pKeyboard_0_->pSelectedKey_0_;
    if (selectedKey == 0 || selectedKey->sizeType_e_ == 3) return;
    Struct_ov023_021e6b8c_4* metatile = &profileMenu->pMetatiles_1364_[selectedKey->sizeType_e_ + 15];
    short buttonWidth;
    short buttonHeight;
    GetButtonSize_ov003_0215ec68(selectedKey->sizeType_e_, &buttonWidth, &buttonHeight);
    Struct_ov023_021e6b8c rects[3];
    for (int i = 0; i < 3; i++) {
        rects[i].characterOffset_0_ = 0;
        rects[i].x_4_ = 0;
        rects[i].y_6_ = 0;
        rects[i].width_8_ = 0;
        rects[i].height_a_ = 0;
    }
    BuildCanvasRectsFromMetatile_0205b890(rects, 3, metatile);
    int x = 0;
    characterDataSize = 0;
    for (int i = 0; i < 3; i++) {
        rects[i].x_4_ = x;
        x += rects[i].width_8_;
        characterDataSize += (rects[i].width_8_ * rects[i].height_a_) >> 1;
    }
    Struct_ov023_021e6b8c_3 metatileHeader = *metatile;
    characterOffset = (unsigned short)(metatileHeader.pAttributes_4_->word2_4_ & 0x3ff) << 5;
    memcpy(profileMenu->pCharacterData_137c_, (const void*)(0x6400000 + characterOffset), characterDataSize);
    unsigned char activeLayout = profileMenu->pKeyboard_0_->activeLayout_1e_;
    unsigned char isShiftOn = profileMenu->pKeyboard_0_->isShiftOn_20_;
    const char* label = selectedKey->pLabel_4_;
    if (selectedKey->keyAction_d_ == 0 && (isShiftOn != 0 || (activeLayout & 2) != 0)) label = selectedKey->pShiftedLabel_8_;
    int labelX = (buttonWidth - func_020420e8(label, 1)) >> 1;
    Canvas_020200c0_4 canvas;
    InitCanvas_0205b20c(&canvas);
    SetCanvasCharacterData_0205b220(&canvas, (int)profileMenu->pCharacterData_137c_);
    SetCanvasRects_0205b228(&canvas, (int)rects, 3);
    FillCanvasRect_0205b734(&canvas, 9, 9, (short)(buttonWidth + 7), (short)(buttonHeight + 7), 9);
    DrawCanvasText_0205b234(&canvas, (short)(labelX + 8), 10, label, 2, 1);
    CleanInvalidateCacheRange((const void*)(profileMenu->pCharacterData_137c_), characterDataSize);
    LoadToMainObjVRAM(profileMenu->pCharacterData_137c_, characterOffset, characterDataSize);
    CleanCacheRange(profileMenu->pCharacterData_137c_, characterDataSize);
}
