#include <globaldefs.h>

extern "C" void LoadToSubBG2ScreenData(int, int, unsigned int);

// USA: func_020bbb98
extern "C" ARM void func_020bbb98(int arg0, int arg1, unsigned int arg2) {
    LoadToSubBG2ScreenData(arg0, arg1, arg2);
}
