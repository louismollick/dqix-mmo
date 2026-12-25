#include <globaldefs.h>

extern "C" void LoadToSubBG3ScreenData(int, int, unsigned int);

// USA: func_020bbb8c
extern "C" ARM void func_020bbb8c(int arg0, int arg1, unsigned int arg2) {
    LoadToSubBG3ScreenData(arg0, arg1, arg2);
}
