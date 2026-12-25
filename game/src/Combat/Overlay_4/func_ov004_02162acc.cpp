#define R(j,u) (u)
#include <globaldefs.h>

extern "C" void* FindMenuObject_ov004_0215e47c(void* menu, int id);
extern "C" void func_ov023_021fcc68(void* arg0, void* arg1);
extern "C" void func_ov023_021f66f4(void* arg0, int arg1, void* arg2);

// USA: func_ov004_02162acc
extern "C" ARM int func_ov004_02162acc(void* arg0) {
    void* var0 = FindMenuObject_ov004_0215e47c(arg0, 0x82);
    if (var0 != NULL) {
        func_ov023_021fcc68(var0, arg0);
        func_ov023_021f66f4(arg0, 0x86, (void*)1);
    }
    return 0;
}
