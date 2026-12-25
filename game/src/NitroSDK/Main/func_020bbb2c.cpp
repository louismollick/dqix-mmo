#include <globaldefs.h>

extern "C" void LoadToMainObjVRAM(int, int, unsigned int);

// USA: func_020bbb2c
extern "C" ARM void func_020bbb2c(int arg0, int arg1, unsigned int arg2) {
    LoadToMainObjVRAM(arg0, arg1, arg2);
}
