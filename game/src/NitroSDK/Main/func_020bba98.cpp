#include <globaldefs.h>

extern "C" ARM void LoadToMainBG2ScreenData(int arg0, int arg1, unsigned int arg2);

// USA: func_020bba98
extern "C" ARM void func_020bba98(int arg0, int arg1, unsigned int arg2) {
    LoadToMainBG2ScreenData(arg0, arg1, arg2);
}
