#include <globaldefs.h>

struct Struct_020546c8;
extern "C" void* GetBeffFile_02055080(struct Struct_020546c8* beffResource);

struct Struct_020550d8 {
    char unknown_0_[0xc];
    void* pLaunchKeys_c_;
};

// USA: GetBeffLaunchKeys_020550d8
extern "C" ARM void* GetBeffLaunchKeys_020550d8(struct Struct_020546c8* beffResource) {
    struct Struct_020550d8* beffFile = (struct Struct_020550d8*)GetBeffFile_02055080(beffResource);
    return beffFile == NULL ? NULL : beffFile->pLaunchKeys_c_;
}
