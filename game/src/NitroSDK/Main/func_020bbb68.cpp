#include <globaldefs.h>

extern "C" void LoadToSubBG0ScreenData(int arg0, int arg1, unsigned int arg2);

// USA: func_020bbb68
extern "C" ARM void func_020bbb68(int arg0, int arg1, unsigned int arg2) {
    LoadToSubBG0ScreenData(arg0, arg1, arg2);
}
