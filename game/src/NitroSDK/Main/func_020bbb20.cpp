#include <globaldefs.h>

extern "C" ARM void LoadToMainOAM(int arg0, int arg1, unsigned int arg2);

// USA: func_020bbb20
extern "C" ARM void func_020bbb20(int arg0, int arg1, unsigned int arg2) {
    LoadToMainOAM(arg0, arg1, arg2);
}
