#include <globaldefs.h>

extern unsigned short gIsMainDisplayOn_020f226c;
extern unsigned short gMainDisplayMode_02111220;

// USA: func_020c3898
extern "C" ARM void func_020c3898(void) {
    volatile unsigned int* var0 = (volatile unsigned int*)0x4000000;
    unsigned int var1 = *var0;
    gIsMainDisplayOn_020f226c = 0;
    gMainDisplayMode_02111220 = (unsigned short)((var1 & 0x30000) >> 16);
    *var0 = var1 & ~0x30000;
}
