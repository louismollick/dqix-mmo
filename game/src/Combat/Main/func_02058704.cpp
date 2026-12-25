#include <globaldefs.h>

struct Struct_02057930;
extern "C" unsigned char* InitEffectSlot_02059cb4(unsigned char* arg0);
extern "C" void ResetEffectManager_02057930(struct Struct_02057930* effectManager);

struct EffectSlot_02058704_2 { unsigned char unknown_0_[0xd4]; };
struct EffectManager_02058704 {
    int unknown_0_;                       // 0x0
    int unknown_4_;                       // 0x4
    struct EffectSlot_02058704_2 effectSlots_8_[16]; // 0x8 .. 0xd48
};

// USA: InitEffectManager_02058704
extern "C" ARM struct EffectManager_02058704* InitEffectManager_02058704(struct EffectManager_02058704* effectManager) {
    struct EffectSlot_02058704_2* slot = effectManager->effectSlots_8_;
    do {
        InitEffectSlot_02059cb4((unsigned char*)slot);
        slot++;
    } while (slot < &effectManager->effectSlots_8_[16]);
    ResetEffectManager_02057930((struct Struct_02057930*)effectManager);
    return effectManager;
}
