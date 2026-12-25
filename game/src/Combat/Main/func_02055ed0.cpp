#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

struct Struct_02055ed0_3;
extern "C" void func_02058c88(struct Struct_02055ed0_3* arg0);

struct Struct_02055ed0 {
    char unknown_0_[0x2c];
    unsigned char isActive_2c_;
    char unknown_2d_[0x148 - 0x2d];
    struct Struct_02055ed0* pNext_148_;
};

struct Struct_02055ed0_2 {
    char unknown_0_[0x28];
    SafeAllocator* pAllocator_28_;
    char unknown_2c_[0x34 - 0x2c];
    struct Struct_02055ed0* pParticles_34_;
};

// USA: GetFreeBeffParticle_02055ed0
extern "C" ARM struct Struct_02055ed0* GetFreeBeffParticle_02055ed0(struct Struct_02055ed0_2* emitter) {
    struct Struct_02055ed0** link = &emitter->pParticles_34_;
    struct Struct_02055ed0* particle;
    while ((particle = *link) != 0) {
        if (particle->isActive_2c_ == 0) {
            return particle;
        }
        link = &particle->pNext_148_;
    }
    struct Struct_02055ed0* newParticle = 0;
    SafeAllocator* allocator = emitter->pAllocator_28_;
    int isAllocated;
    if (allocator == 0) {
        isAllocated = 0;
    } else {
        newParticle = (struct Struct_02055ed0*)allocator->Allocate(sizeof(struct Struct_02055ed0));
        if (newParticle == 0) {
            isAllocated = 0;
        } else {
            func_02058c88((struct Struct_02055ed0_3*)newParticle);
            newParticle->pNext_148_ = 0;
            isAllocated = 1;
        }
    }
    if (!isAllocated) {
        return 0;
    }
    func_02058c88((struct Struct_02055ed0_3*)newParticle);
    newParticle->pNext_148_ = 0;
    *link = newParticle;
    return newParticle;
}
