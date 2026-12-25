#include <globaldefs.h>

#include "Combat/DistanceSort.h"

// USA: DrawEffectParticles_0205578c
extern "C" ARM void DrawEffectParticles_0205578c(int *effect) {
    int emitterAddress = effect[1];
    if (emitterAddress == 0) return;
    DrawBeffParticles_0205765c(emitterAddress);
}
