#include <globaldefs.h>

extern "C" void ReleaseItemInfoPanel_ov023_021dc354(void *panel, int arg1, int arg2, int arg3);

// USA: func_ov023_021fbdbc
extern "C" ARM void func_ov023_021fbdbc(void *arg0, int arg1, int arg2, int arg3) {
    ReleaseItemInfoPanel_ov023_021dc354((char*)arg0 + 0x20, arg1, arg2, arg3);
}
