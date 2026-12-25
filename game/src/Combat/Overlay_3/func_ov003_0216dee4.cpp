#include <globaldefs.h>
#include "Graphics/OBJSpriteSet.h"

struct Struct_ov003_0216dee4_2 {
    char unknown_0_[0x14];
    int positionX_14_;
    int positionY_18_;
    char unknown_1c_[0x22 - 0x1c];
    unsigned char destinationObjIndex_22_;
    char unknown_23_[0x25 - 0x23];
    unsigned char paletteIndex_25_;
    unsigned char priority_26_;
};

struct Struct_ov003_0216dee4 {
    char unknown_0_[0x40];
    struct Struct_ov003_0216dee4_2* pMetatiles_40_;
};


// USA: DrawGuestListMetatileAt_ov003_0216dee4
extern "C" ARM void DrawGuestListMetatileAt_ov003_0216dee4(struct Struct_ov003_0216dee4* spriteSet, int metatileIndex, int x, int y, int destinationObjIndex, int paletteIndex, int priority) {
    struct Struct_ov003_0216dee4_2* metatile = (struct Struct_ov003_0216dee4_2*)((char*)spriteSet->pMetatiles_40_ + metatileIndex * 0x28);
    if (metatile == 0) return;
    metatile->positionX_14_ = x << 12;
    metatile->positionY_18_ = y << 12;
    if (destinationObjIndex >= 0) metatile->destinationObjIndex_22_ = (unsigned char)destinationObjIndex;
    if (paletteIndex >= 0) metatile->paletteIndex_25_ = (unsigned char)paletteIndex;
    if (priority >= 0) metatile->priority_26_ = (unsigned char)priority;
    ((OBJSpriteSet*)(spriteSet))->DrawMetatile((OBJSpriteSet::Metatile*)(metatile));
}
