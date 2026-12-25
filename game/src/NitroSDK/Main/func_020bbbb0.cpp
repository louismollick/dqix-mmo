#include <globaldefs.h>

extern "C" void LoadToSubObjStandardPalette(int, int, unsigned int);

// USA: func_020bbbb0
extern "C" ARM void func_020bbbb0(int arg0, int arg1, unsigned int arg2) {
    LoadToSubObjStandardPalette(arg0, arg1, arg2);
}
