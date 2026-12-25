#include <globaldefs.h>

extern "C" int UpdateBeffEmitter_02057334(int);

// USA: UpdateEffectParticles_02055774
extern "C" ARM int UpdateEffectParticles_02055774(int* effect) {
    int emitterAddress = effect[1];
    if (emitterAddress == 0) return emitterAddress;
    return UpdateBeffEmitter_02057334(emitterAddress);
}
