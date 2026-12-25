#include <globaldefs.h>

struct Struct_020546c8;
extern "C" void* GetBeffFile_02055080(struct Struct_020546c8* beffResource);

struct Struct_020550c0 {
    char unknown_0_[0x8];
    void* pSpawnConfig_8_;
};

// USA: GetBeffSpawnConfig_020550c0
extern "C" ARM void* GetBeffSpawnConfig_020550c0(struct Struct_020546c8* beffResource) {
    struct Struct_020550c0* beffFile = (struct Struct_020550c0*)GetBeffFile_02055080(beffResource);
    return beffFile == NULL ? NULL : beffFile->pSpawnConfig_8_;
}
