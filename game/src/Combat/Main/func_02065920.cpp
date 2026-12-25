#include <globaldefs.h>
#define IS_JPN 0


extern "C" void ReleaseMessageTextGlyphs_0206b104(void* window);
extern "C" void func_0206b224(void* arg0, int arg1);

// USA: func_02065920
extern "C" ARM void func_02065920(unsigned char* arg0, unsigned int arg1) {
    if (
        (arg0 + 0x1000)[0x9d0] != 0
        || *(int*)(arg0 + (IS_JPN ? 0x870 : 0x9a0)) != 4) return;
    arg0[(IS_JPN ? 0x7e2 : 0x912)] = 0;
    if (arg1 < (arg0 + 0x1000)[(IS_JPN ? 0x78d : 0x95f)]) {
        (arg0 + 0x1000)[(IS_JPN ? 0x78d : 0x95f)] -= arg1;
        return;
    }
    (arg0 + 0x1000)[(IS_JPN ? 0x78d : 0x95f)] = 0;
    (arg0 + 0x1000)[(IS_JPN ? 0x7de : 0x9ae)] = 0;
    (arg0 + 0x1000)[(IS_JPN ? 0x7df : 0x9af)] = 0;
    (arg0 + 0x1000)[(IS_JPN ? 0x7fe : 0x9cd)] = 1;
    *(int*)(arg0 + (IS_JPN ? 0xc : 0x40)) = 0;
    *(int*)(arg0 + (IS_JPN ? 0x10 : 0x44)) = 0;
    ReleaseMessageTextGlyphs_0206b104(arg0);
    *(int*)(arg0 + (IS_JPN ? 0x870 : 0x9a0)) = 5;
    func_0206b224(arg0, 5);
}
