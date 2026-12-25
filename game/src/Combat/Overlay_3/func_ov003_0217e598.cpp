#include <globaldefs.h>

extern "C" void func_ov003_021685a8(int);

// USA: func_ov003_0217e598
extern "C" ARM void func_ov003_0217e598(int* arg0) {
    if (arg0[8] != 0) {
        func_ov003_021685a8(arg0[8]);
    }
}
