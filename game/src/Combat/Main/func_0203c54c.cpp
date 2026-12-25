#include <globaldefs.h>

#if defined(jpn)
struct SpriteTextSlot_0203c54c_2 {
    short unknown_0_;
    short unknown_2_;
    char unknown_4_[10];
    unsigned char refCount_e_;
    unsigned char unknown_f_;
};

struct SpriteTextManager_0203c54c {
    void* unknown_0_;
    SpriteTextSlot_0203c54c_2 slots_4_[96];
    int unknown_604_;
    char* unknown_608_;
    unsigned int unknown_60c_;
    unsigned short unknown_610_;
    unsigned short usedSlotCount_612_;
    unsigned char unknown_614_[256];
};

extern "C" void ClearSpriteTextSlot_0203be8c(char* slot);
#else
extern "C" void ClearSpriteTextSlot_0203be8c(char* slot);
#endif

// USA: ReleaseSpriteTextSlots_0203c54c
extern "C" ARM void ReleaseSpriteTextSlots_0203c54c(char* spriteTextManager, short* slotIndices) {
#if defined(jpn)
    if (slotIndices == NULL) return;
    SpriteTextManager_0203c54c* manager = reinterpret_cast<SpriteTextManager_0203c54c*>(spriteTextManager);
    SpriteTextSlot_0203c54c_2* secondSlot;
    for (int i = 0; i < 10; ++i) {
        short pairIndex = slotIndices[i];
        if (pairIndex < 0) continue;
        SpriteTextSlot_0203c54c_2* firstSlot = &manager->slots_4_[pairIndex];
        secondSlot = &manager->slots_4_[pairIndex + 1];
        if (firstSlot->refCount_e_ == 0) continue;
        slotIndices[i] = -1;
        --firstSlot->refCount_e_;
        --secondSlot->refCount_e_;
        if (firstSlot->refCount_e_ != 0) continue;
        ClearSpriteTextSlot_0203be8c(reinterpret_cast<char*>(firstSlot));
        ClearSpriteTextSlot_0203be8c(reinterpret_cast<char*>(secondSlot));
        manager->usedSlotCount_612_ -= 2;
    }
#else
    short slotIndex = *slotIndices;
    int refCount;
    char* slot;
    if (slotIndex < 0) return;
    slot = spriteTextManager + 4 + slotIndex * 0x28;
    *slotIndices = -1;
    refCount = ((unsigned char*)slot)[0x24];
    if (refCount == 0) return;
    refCount = refCount - 1;
    ((unsigned char*)slot)[0x24] = refCount;
    if ((refCount & 0xff) != 0) return;
    ClearSpriteTextSlot_0203be8c(slot);
    *(unsigned short*)(spriteTextManager + 0x512) -= 1;
#endif
}
