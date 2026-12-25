#include <globaldefs.h>

extern "C" void func_02059cfc(unsigned char* arg0, int arg1, int arg2);

struct EffectManager_020579b4 {
    int unknown_0_;                       // 0x0
    int unknown_4_;                       // 0x4
    unsigned char effectSlots_8_[16][0xd4];  // 0x8 ..
};

// USA: UpdateEffects_020579b4
extern "C" ARM void UpdateEffects_020579b4(EffectManager_020579b4* effectManager, int ticks) {
    int i;
    for (i = 0; i < 16; i++) {
        func_02059cfc(effectManager->effectSlots_8_[i], ticks, i + 0xd0);
    }
}
