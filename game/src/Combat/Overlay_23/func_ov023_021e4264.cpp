#if defined(jpn)
enum {Enum_ov023_021e4264_1588=0x56c};
#else
enum {Enum_ov023_021e4264_1588=0x634};
#endif
#include <globaldefs.h>
#include "Graphics/OBJSpriteSet.h"

extern "C" void GetLayoutGroupFirstElementPosition_ov023_021e2bdc(void* layout, int groupId, short* outX, short* outY);

struct Struct_ov023_021e4264 {
    char unknown_0_[0xc8];
    void* pSpriteSet_c8_;
    void* pMetatiles_cc_;
    char unknown_d0_[Enum_ov023_021e4264_1588 - 0xd0];
    unsigned short flags_634_;
};

struct Struct_ov023_021e4264_2 {
    char unknown_0_[0x14];
    int positionX_14_;
    int positionY_18_;
    char unknown_1c_[0x22 - 0x1c];
    unsigned char destinationObjIndex_22_;
    char unknown_23_[0x26 - 0x23];
    unsigned char priority_26_;
};

// USA: DrawEquipMenuShoulderButtons_ov023_021e4264
extern "C" ARM void DrawEquipMenuShoulderButtons_ov023_021e4264(Struct_ov023_021e4264* equipMenu) {
    short x, y;
    Struct_ov023_021e4264_2* metatiles = (Struct_ov023_021e4264_2*)equipMenu->pMetatiles_cc_;
    GetLayoutGroupFirstElementPosition_ov023_021e2bdc((char*)equipMenu + 0xd4, 0x11, &x, &y);
    if (equipMenu->flags_634_ & 0x100) {
        x--;
        y++;
    }
    Struct_ov023_021e4264_2* leftButton = (Struct_ov023_021e4264_2*)((char*)metatiles + 0x50);
    leftButton->positionX_14_ = x << 12;
    leftButton->positionY_18_ = y << 12;
    leftButton->destinationObjIndex_22_ = 0x7f;
    leftButton->priority_26_ = 2;
    ((OBJSpriteSet*)(equipMenu->pSpriteSet_c8_))->DrawMetatile((OBJSpriteSet::Metatile*)(leftButton));

    metatiles = (Struct_ov023_021e4264_2*)equipMenu->pMetatiles_cc_;
    GetLayoutGroupFirstElementPosition_ov023_021e2bdc((char*)equipMenu + 0xd4, 0x12, &x, &y);
    if (equipMenu->flags_634_ & 0x200) {
        x++;
        y++;
    }
    Struct_ov023_021e4264_2* rightButton = (Struct_ov023_021e4264_2*)((char*)metatiles + 0x78);
    rightButton->positionX_14_ = x << 12;
    rightButton->positionY_18_ = y << 12;
    rightButton->destinationObjIndex_22_ = 0x7e;
    rightButton->priority_26_ = 2;
    ((OBJSpriteSet*)(equipMenu->pSpriteSet_c8_))->DrawMetatile((OBJSpriteSet::Metatile*)(rightButton));
}
