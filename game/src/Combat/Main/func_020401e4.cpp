#include <globaldefs.h>

struct Struct_020401e4 {
    int slotCount_0_;
    unsigned char loadCount_4_;
    unsigned char unknown_5_;
    unsigned char unknown_6_[2];
    int pSlots_8_;
};

// USA: ClearNPCSpriteCache_020401e4
extern "C" ARM void ClearNPCSpriteCache_020401e4(struct Struct_020401e4* spriteCache) {
    spriteCache->pSlots_8_ = 0;
    spriteCache->slotCount_0_ = 0;
    spriteCache->loadCount_4_ = 0;
    spriteCache->unknown_5_ = 0;
}
