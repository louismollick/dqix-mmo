#include <globaldefs.h>

extern "C" void func_ov003_02168560(int);

// USA: func_ov003_0217e580
extern "C" ARM void func_ov003_0217e580(int* arg0) {
    if (arg0[8] != 0) {
        func_ov003_02168560(arg0[8]);
    }
}
