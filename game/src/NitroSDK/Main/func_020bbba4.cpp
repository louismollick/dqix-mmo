#include <globaldefs.h>

extern "C" void LoadToSubBG3ScreenData(int, int, unsigned int);

// USA: func_020bbba4
extern "C" ARM void func_020bbba4(int arg0, int arg1, unsigned int arg2) {
    LoadToSubBG3ScreenData(arg0, arg1, arg2);
}
