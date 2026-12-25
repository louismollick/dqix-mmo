#include <globaldefs.h>

extern "C" void __clear(void* arg0, int arg1);
extern "C" int sprintf(void* arg0, const void* arg1, ...);
extern "C" int func_020420e8(void* arg0, int arg1);
extern "C" void func_0204f41c(void* arg0, short arg1, short arg2, void* arg3, int arg4, int arg5, void* arg6, void* arg7, int arg8);
extern char data_ov023_021fdb28;

// USA: func_ov023_021db3c0
extern "C" ARM void func_ov023_021db3c0(void* arg0, int arg1, short arg2, float arg3, unsigned char arg4) {
    char var8[0x40];
    __clear(var8, 0x40);
    sprintf(var8, &data_ov023_021fdb28, (double)arg3);
    int var9 = func_020420e8(var8, 0);
    short var10 = (short)(arg1 - var9);
    short var11;
    short var12;
    func_0204f41c(arg0, var10, arg2, var8, 8, arg4, &var11, &var12, 0);

}
