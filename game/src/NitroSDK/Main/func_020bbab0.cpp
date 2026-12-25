#include <globaldefs.h>

extern "C" ARM void LoadToMainObjStandardPalette(int arg0, int arg1, unsigned int arg2);

// USA: func_020bbab0
extern "C" ARM void func_020bbab0(int arg0, int arg1, unsigned int arg2) {
    LoadToMainObjStandardPalette(arg0, arg1, arg2);
}
