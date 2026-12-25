#include <globaldefs.h>

struct Struct_020546c8;
extern "C" void* GetBeffFile_02055080(struct Struct_020546c8* beffResource);

struct Struct_02055108 {
    char unknown_0_[0x14];
    void* pParticleSettings_14_;
};

// USA: GetBeffParticleSettings_02055108
extern "C" ARM void* GetBeffParticleSettings_02055108(struct Struct_020546c8* beffResource) {
    struct Struct_02055108* beffFile = (struct Struct_02055108*)GetBeffFile_02055080(beffResource);
    return beffFile == NULL ? NULL : beffFile->pParticleSettings_14_;
}
