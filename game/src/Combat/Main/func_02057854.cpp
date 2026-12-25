#include <globaldefs.h>

struct Struct_02057334_2 {
    char unknown_0_[0x4];
    unsigned int age_4_;
    unsigned int lifetime_8_;
    unsigned char unknown_c_;
    char unknown_d_[0x34 - 0xd];
    struct Struct_02057334_2* pParticles_34_;
    unsigned char isEndingParticlesWithEmitter_38_;
    unsigned char unknown_39_;
    char unknown_3a_[0x148 - 0x3a];
    struct Struct_02057334_2* unknown_148_;
};

// USA: HasBeffEmitterFinished_02057854
extern "C" ARM int HasBeffEmitterFinished_02057854(struct Struct_02057334_2* emitter) {
    struct Struct_02057334_2* particle;
    if (emitter->unknown_c_ != 0) return 0;
    if (emitter->unknown_39_ != 0) return 0;
    if (emitter->isEndingParticlesWithEmitter_38_ == 0) {
        for (particle = emitter->pParticles_34_; particle != 0; particle = particle->unknown_148_) {
            int isParticleFinished;
            if (particle->unknown_c_ != 0) {
                isParticleFinished = 0;
            } else {
                isParticleFinished = particle->lifetime_8_ <= particle->age_4_;
            }
            if (!isParticleFinished) return 0;
        }
    }
    return emitter->lifetime_8_ < emitter->age_4_;
}
