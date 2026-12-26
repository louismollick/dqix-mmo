#include <globaldefs.h>

extern "C" int CountSetBits_020d1ae4(unsigned int);
extern "C" unsigned short GetLocalWirelessLinkConsoleMask_0202d698(void);

#pragma optimize_for_size off
// USA: func_0202bc00
extern "C" ARM void func_0202bc00(void* arg0) {
    unsigned short* var0 = (unsigned short*)((char*)arg0 + 0x102a);
    *var0 = *var0 + 1;
    unsigned char* var1 = (unsigned char*)((char*)arg0 + 0x1029);
    int var2 = (CountSetBits_020d1ae4(GetLocalWirelessLinkConsoleMask_0202d698()) - 1) & 0xff;
    *var1 = (*var1 & ~7) | (var2 & 7);
}
