#include <globaldefs.h>

extern "C" void ReleaseOBJIndices_ov023_021f6c3c(void*, unsigned int, unsigned int, unsigned int);
extern "C" void ReleaseOBJVRAMRange_ov023_021f6d9c(void* objectList, void* range);
extern "C" void ReleaseOBJPalette_ov023_021f6e34(void* objectList, int isSubScreen, unsigned int paletteIndex);

// USA: func_ov023_021fb640
extern "C" ARM void func_ov023_021fb640(void* arg0, void* arg1) {
    ReleaseOBJIndices_ov023_021f6c3c(arg1, ((unsigned char*)arg0)[0x7e], *(unsigned short*)((char*)arg0 + 0x90), 1);
    ReleaseOBJVRAMRange_ov023_021f6d9c(arg1, (char*)arg0 + 0x94);
    ReleaseOBJPalette_ov023_021f6e34(arg1, ((unsigned char*)arg0)[0x7e], *(unsigned int*)((char*)arg0 + 0x5c));
}
