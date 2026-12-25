#include <globaldefs.h>

extern "C" void LoadToSubObjVRAM(int, int, unsigned int);

// USA: func_020bbc2c
extern "C" ARM void func_020bbc2c(int arg0, int arg1, unsigned int arg2) {
    LoadToSubObjVRAM(arg0, arg1, arg2);
}
