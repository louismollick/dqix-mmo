#if defined(jpn)
enum {Enum_ov023_021dd404_1792=0x600, Enum_ov023_021dd404_116=0xf0, Enum_ov023_021dd404_1947=0x717, Enum_ov023_021dd404_520=0x204, Enum_ov023_021dd404_300=0x128};
#else
enum {Enum_ov023_021dd404_1792=0x700, Enum_ov023_021dd404_116=0x74, Enum_ov023_021dd404_1947=0x79b, Enum_ov023_021dd404_520=0x208, Enum_ov023_021dd404_300=0x12c};
#endif
#include <globaldefs.h>
#include "Graphics/OBJSpriteSet.h"


struct Struct_ov023_021dd404 {
    unsigned char unknown_0_0_:1;
    unsigned char isShown_0_1_:1;
    unsigned char unknown_0_2_:6;
};

struct Struct_ov023_021dd404_2 {
    char unknown_0_[Enum_ov023_021dd404_116];
    unsigned short flags_74_;
    char unknown_76_[0x7b - 0x76];
    signed char isEmbedded_7b_;
    char unknown_7c_[0x7d - 0x7c];
    signed char loadedSpriteSet_7d_;
};

// USA: DrawItemInfoPanelRecipeFrame_ov023_021dd404
extern "C" ARM void DrawItemInfoPanelRecipeFrame_ov023_021dd404(char* panel) {
    if (((Struct_ov023_021dd404_2*)(panel + Enum_ov023_021dd404_1792))->isEmbedded_7b_ == 1) {
        if (!((Struct_ov023_021dd404*)(panel + Enum_ov023_021dd404_1947))->isShown_0_1_) return;
        Struct_ov023_021dd404_2* embeddedView = (Struct_ov023_021dd404_2*)(panel + Enum_ov023_021dd404_1792);
        if (!(embeddedView->flags_74_ & 0x2000)) return;
    }
    signed char loadedSpriteSet = ((Struct_ov023_021dd404_2*)(panel + Enum_ov023_021dd404_1792))->loadedSpriteSet_7d_;
    if (loadedSpriteSet == 1) {
        Struct_ov023_021dd404_2* firstSetView = (Struct_ov023_021dd404_2*)(panel + Enum_ov023_021dd404_1792);
        if (!(firstSetView->flags_74_ & 0x800)) return;
        OBJSpriteSet::Metatile* firstSetMetatile = (OBJSpriteSet::Metatile*)(panel + Enum_ov023_021dd404_520 + 0x400);
        firstSetMetatile->priority = 1;
        firstSetMetatile->position.x = 0x10000;
        firstSetMetatile->position.y = 0x68000;
        firstSetMetatile->destinationObjIndex = 0x58;
        ((OBJSpriteSet*)(panel + Enum_ov023_021dd404_300))->DrawMetatile(firstSetMetatile);
        return;
    }
    if (loadedSpriteSet == 2) {
        Struct_ov023_021dd404_2* secondSetView = (Struct_ov023_021dd404_2*)(panel + Enum_ov023_021dd404_1792);
        if (!(secondSetView->flags_74_ & 0x800)) return;
        OBJSpriteSet::Metatile* secondSetMetatile = (OBJSpriteSet::Metatile*)(panel + Enum_ov023_021dd404_520 + 0x400);
        secondSetMetatile->priority = 2;
        secondSetMetatile->position.x = 0x10000;
        secondSetMetatile->position.y = 0x68000;
        secondSetMetatile->destinationObjIndex = 0x58;
        ((OBJSpriteSet*)(panel + Enum_ov023_021dd404_300))->DrawMetatile(secondSetMetatile);
        return;
    }
}
