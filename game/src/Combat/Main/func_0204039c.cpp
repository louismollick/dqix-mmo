#include <globaldefs.h>

struct Struct_0203fca0;
extern "C" void func_0203fcd4(struct Struct_0203fca0* arg0);

struct Struct_02040258 {
    unsigned char unknown_0_;
    unsigned char unknown_1_[0x37];
    int useCount_38_;
};
extern "C" void func_02040258(struct Struct_02040258* arg0);

struct Struct_0204039c {
    int slotCount_0_;
    char unknown_4_[4];
    struct Struct_02040258* pSlots_8_;
};

// USA: ReleaseNPCSpriteSlot_0204039c
extern "C" ARM void ReleaseNPCSpriteSlot_0204039c(struct Struct_0204039c* spriteCache, int spriteSlotIndex) {
    struct Struct_02040258* slots = spriteCache->pSlots_8_;
    if (slots == 0) {
        return;
    }
    if (spriteSlotIndex < 0) {
        return;
    }
    if ((unsigned int)spriteCache->slotCount_0_ <= (unsigned int)spriteSlotIndex) {
        return;
    }
    if (slots[spriteSlotIndex].useCount_38_ < 0) {
        return;
    }
    if (slots[spriteSlotIndex].useCount_38_ > 0) {
        slots[spriteSlotIndex].useCount_38_--;
        return;
    }
    func_0203fcd4((struct Struct_0203fca0*)((char*)&slots[spriteSlotIndex] + 0x10));
    func_02040258(&spriteCache->pSlots_8_[spriteSlotIndex]);
}
