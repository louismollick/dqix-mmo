#include <globaldefs.h>

struct Struct_020546c8 {
    char unknown_0_[0x4];
    void* pBeffFile_4_;
};

// USA: GetBeffFile_02055080
extern "C" ARM void* GetBeffFile_02055080(struct Struct_020546c8* beffResource) {
    void* beffFile = beffResource->pBeffFile_4_;
    return beffFile != NULL ? beffFile : NULL;
}
