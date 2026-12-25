#include <globaldefs.h>

// USA: ResetLayout_ov023_021e20c0
extern "C" ARM void ResetLayout_ov023_021e20c0(void* layout) {
    char* layoutBytes = (char*)layout;
    *(unsigned int*)(layoutBytes + 0x0) = 0;
    *(unsigned int*)(layoutBytes + 0x4) = 0;
    *(unsigned int*)(layoutBytes + 0x8) = 0;
    *(unsigned int*)(layoutBytes + 0xc) = 0;
    *(unsigned short*)(layoutBytes + 0x10) = 0;
    *(unsigned short*)(layoutBytes + 0x12) = 0;
    *(unsigned short*)(layoutBytes + 0x14) = 0;
    *(unsigned short*)(layoutBytes + 0x16) = 0;
#if !defined(jpn)
    *(unsigned short*)(layoutBytes + 0x48) = 0;
    *(unsigned short*)(layoutBytes + 0x4a) = 0;
#endif
}
