#if defined(jpn)
#define R(j,u) (j)
#else
#define R(j,u) (u)
#endif
#include "globaldefs.h"

struct Struct_ov005_0215436c_4 { unsigned char unknown_0_[0x70]; };
struct Struct_ov005_02155424 {
    unsigned char unknown_0_[0x1c];
    int positionX_1c_, positionY_20_, positionZ_24_;
    unsigned char unknown_28_[0x88 - 0x28];
};
struct Struct_ov005_02155424_2 {
    int unknown_0_;
    Struct_ov005_0215436c_4* pTextureArena_4_;
    Struct_ov005_02155424* pItemSprite_8_;
    int positionX_c_, positionY_10_;
    unsigned char unknown_14_[8];
};
struct Struct_ov005_02155424_3 {
    unsigned char unknown_0_[0x304];
    Struct_ov005_0215436c_4 cellTextureArenas_304_[24];
    unsigned char unknown_d84_[R(0x2d08, 0x2d90) - 0x304 - 24 * 0x70];
    Struct_ov005_02155424_2 itemSlots_2d90_[24];
    Struct_ov005_02155424 cellSprites_3030_[24];
};

extern "C" ARM void InitEquipMenuCells_ov005_02155424(Struct_ov005_02155424_3* equipMenuUI) {
    for (int i = 0; i < 8; ++i) {
        Struct_ov005_02155424_2* cell = &equipMenuUI->itemSlots_2d90_[i];
        cell->pTextureArena_4_ = &equipMenuUI->cellTextureArenas_304_[i];
        cell->pItemSprite_8_ = &equipMenuUI->cellSprites_3030_[i];
        cell->positionX_c_ = 133 << 12;
        cell->positionY_10_ = 22 << 12;
        Struct_ov005_02155424* itemSprite = cell->pItemSprite_8_;
        itemSprite->positionX_1c_ = 133 << 12;
        itemSprite->positionY_20_ = 22 << 12;
        itemSprite->positionZ_24_ = 0;
    }
    for (int i = 0; i < 16; ++i) {
        Struct_ov005_02155424_2* cell = &equipMenuUI->itemSlots_2d90_[i + 8];
        cell->pTextureArena_4_ = &equipMenuUI->cellTextureArenas_304_[i + 8];
        cell->pItemSprite_8_ = &equipMenuUI->cellSprites_3030_[i + 8];
        int column = (i % 16) % 4;
        int row = (i % 16) / 4;
        int x = (column * 26 + 141) << 12;
        int y = (row * 26 + 52) << 12;
        cell->positionX_c_ = x;
        cell->positionY_10_ = y;
        Struct_ov005_02155424* itemSprite = cell->pItemSprite_8_;
        itemSprite->positionX_1c_ = x;
        itemSprite->positionY_20_ = y;
        itemSprite->positionZ_24_ = 0;
    }
}
