#include <globaldefs.h>
#include "Graphics/SpriteAffineTransform.h"
#include "Resource/CharacterCreationUI.h"
#include "Graphics/OBJSpriteSet.h"

struct TextWindowManager_0205d81c;
struct TextWindow_0205d0e0 {
    unsigned char unknown_0_[0xac];
    short tileX_ac_, tileY_ae_;
};
extern "C" TextWindow_0205d0e0* FindTextWindow_0205d81c(TextWindowManager_0205d81c* windowManager, int windowId);

enum { Enum_ov023_021e6b04_4976 = 0x1370, Enum_ov023_021e6b04_172 = 0xac, Enum_ov023_021e6b04_4956 = 0x135c, Enum_ov023_021e6b04_4964 = 0x1364 };

namespace {
struct Struct_ov023_021e6b04 {
    short unknown_0_, unknown_2_;
    unsigned char unknown_4_[0xe - 4];
    unsigned char unknown_e_;
};
struct Struct_ov023_021e6b04_2 {
    Struct_ov023_021e6b04* unknown_0_;
};
struct Struct_ov023_021e6b04_3 {
    Struct_ov023_021e6b04_2* unknown_0_;
    unsigned char unknown_4_[Enum_ov023_021e6b04_172 - 4];
    Struct_ov023_021d9c7c unknown_ac_;
    unsigned char unknown_168_[Enum_ov023_021e6b04_4956 - Enum_ov023_021e6b04_172 - sizeof(Struct_ov023_021d9c7c)];
    SpriteSet_0205ac40* unknown_135c_;
    unsigned char unknown_1360_[Enum_ov023_021e6b04_4964 - Enum_ov023_021e6b04_4956 - 4];
    Sprite_0205ac40_2* unknown_1364_;
    unsigned char unknown_1368_[Enum_ov023_021e6b04_4976 - Enum_ov023_021e6b04_4964 - 4];
    unsigned char unknown_1370_;
    unsigned char unknown_1371_;
};
}

// USA: func_ov023_021e6b04
// JPN: func_ov023_021e7074
extern "C" ARM void func_ov023_021e6b04(char* arg0) {
    Struct_ov023_021e6b04_3* var0 = ((Struct_ov023_021e6b04_3*)(arg0));
    if (var0->unknown_1371_ != 0xe) return;
    if (var0->unknown_1370_ >= 0xa) return;

    TextWindow_0205d0e0* var1 = FindTextWindow_0205d81c(((TextWindowManager_0205d81c*)(&var0->unknown_ac_)), 0xe);
    if (var1 == NULL) return;

    Struct_ov023_021e6b04_2* var12 = var0->unknown_0_;
    Struct_ov023_021e6b04* var13 = var12->unknown_0_;
    if (var13 == NULL) return;

    unsigned char var14 = var13->unknown_e_;
    Sprite_0205ac40_2* var15 = var0->unknown_1364_;
    Sprite_0205ac40_2* var16 = var15 + (var14 + 15);
    short var17 = var13->unknown_0_;
    short var18 = var13->unknown_2_;
    var16->position_14_[0] = var17 << 12;
    var16->position_14_[1] = var18 << 12;
    var16->priorityOverride_26_ = 0;
    ((OBJSpriteSet*)(var0->unknown_135c_))->DrawMetatile((OBJSpriteSet::Metatile*)(var16));
}
