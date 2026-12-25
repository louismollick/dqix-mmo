#include <globaldefs.h>

#if defined(jpn)
#endif
extern "C" void func_ov009_02184c30(void* arg0);

// USA: DrawCompanionCreationTask3D_ov003_0217eedc
extern "C" ARM void DrawCompanionCreationTask3D_ov003_0217eedc(int* task) {
    if (task[7] != 0) {
        func_ov009_02184c30((void*)task[7]);
    }
}
