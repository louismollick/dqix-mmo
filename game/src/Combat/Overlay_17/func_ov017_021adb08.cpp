#include <globaldefs.h>

extern "C" void FreeTeleportTaskAllocator_ov017_021adb1c(void* task);

// USA: func_ov017_021adb08
extern "C" ARM void func_ov017_021adb08(unsigned char* arg0) {
    arg0[1] = 1;
    FreeTeleportTaskAllocator_ov017_021adb1c(arg0);
}
