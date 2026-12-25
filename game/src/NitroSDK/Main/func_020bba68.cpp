#include <globaldefs.h>

extern "C" void LoadToMainBG0ScreenData(int, int, unsigned int);

// USA: func_020bba68
extern "C" ARM void func_020bba68(int arg0, int arg1, unsigned int arg2) {
    LoadToMainBG0ScreenData(arg0, arg1, arg2);
}
