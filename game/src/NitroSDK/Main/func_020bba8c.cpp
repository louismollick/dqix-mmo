#include <globaldefs.h>

extern "C" ARM void LoadToMainBG3ScreenData(int arg0, int arg1, unsigned int arg2);

// USA: func_020bba8c
extern "C" ARM void func_020bba8c(int arg0, int arg1, unsigned int arg2) {
    LoadToMainBG3ScreenData(arg0, arg1, arg2);
}
