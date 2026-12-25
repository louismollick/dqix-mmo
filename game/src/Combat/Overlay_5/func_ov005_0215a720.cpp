#include <globaldefs.h>
#include "Graphics/BGLayer.h"
#if defined(jpn)

#define LOW_REGION(j, u) (j)
#else
#define LOW_REGION(j, u) (u)
#endif


struct Struct_ov005_02153954 {
    char unknown_0_[LOW_REGION(0xea0, 0xea4)];
    char unknown_ea4_[LOW_REGION(0x3d34, 0x3dbc) - LOW_REGION(0xea0, 0xea4)];
    unsigned char unknown_3dbc_;
    char unknown_3dbd_[LOW_REGION(0x3d44, 0x3dcc) - LOW_REGION(0x3d35, 0x3dbd)];
    unsigned int flags_3dcc_;
};

struct BGLayer_0204b010;
struct BGLayer_0204b8d0;


// USA: DrawEquipMenuItemPanel_ov005_0215a720
extern "C" ARM void DrawEquipMenuItemPanel_ov005_0215a720(Struct_ov005_02153954* equipMenuUI) {
    if (!(equipMenuUI->flags_3dcc_ & 0x100))
        return;
    ((BGLayer*)((BGLayer_0204b010*)equipMenuUI->unknown_ea4_))->PrepareIndexBuffer((void*)(0));
    ((BGLayer*)((BGLayer_0204b8d0*)equipMenuUI->unknown_ea4_))->BlitSpriteByIndex(0, 0, 0, 0x10, 0, 0x10, 0x16, 0xffff);
    ((BGLayer*)((BGLayer_0204b8d0*)equipMenuUI->unknown_ea4_))->BlitSpriteByIndex((unsigned char)(equipMenuUI->unknown_3dbc_ + 1), 0, 0, (short)(equipMenuUI->unknown_3dbc_ * 2 + 0xf), 0, 4, 3, 0xffff);
    ((BGLayer*)(equipMenuUI->unknown_ea4_))->CleanIndexBufferCache((const void*)(0));
}
