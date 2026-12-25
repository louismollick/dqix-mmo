#include <globaldefs.h>

struct Struct_02059720 {
    char unknown_0_[4];
    unsigned int age_4_;
    unsigned int lifetime_8_;
    unsigned char isEndedByAnimation_c_;
};

// USA: IsBeffParticleExpired_02059a2c
extern "C" ARM int IsBeffParticleExpired_02059a2c(struct Struct_02059720* particle) {
    if (particle->isEndedByAnimation_c_ != 0) return 0;
    return particle->lifetime_8_ <= particle->age_4_;
}
