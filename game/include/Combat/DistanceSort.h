#pragma once

struct Struct_02056c3c {
    void *pParticle_0_;
    union {
        int distanceBits_4_;
        float distance_4_;
    };
};

extern "C" void SortParticlesByDistance_02056c3c(void *emitter, Struct_02056c3c *distanceEntries, const int first, const int last);
extern "C" void DrawBeffParticles_0205765c(int emitterAddress);
extern "C" void DrawEffectParticles_0205578c(int *effect);
