#include <globaldefs.h>

struct Struct_020546c8;
extern "C" void* GetBeffFile_02055080(struct Struct_020546c8* beffResource);

struct Struct_02055120 {
    char unknown_0_[0x18];
    void* pParticleColorKeys_18_;
};

// USA: GetBeffParticleColorKeys_02055120
extern "C" ARM void* GetBeffParticleColorKeys_02055120(struct Struct_020546c8* beffResource) {
    struct Struct_02055120* beffFile = (struct Struct_02055120*)GetBeffFile_02055080(beffResource);
    return beffFile == NULL ? NULL : beffFile->pParticleColorKeys_18_;
}
