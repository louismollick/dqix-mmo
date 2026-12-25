#include <globaldefs.h>

extern "C" void func_ov023_021dfad8(void *arg0, int arg1, int arg2, int arg3);

// USA: func_ov023_021fbdac
extern "C" ARM void func_ov023_021fbdac(void *arg0, int arg1, int arg2, int arg3) {
    func_ov023_021dfad8((char*)arg0 + 0x20, arg1, arg2, arg3);
}
