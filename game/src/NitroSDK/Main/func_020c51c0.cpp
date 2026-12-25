#include <globaldefs.h>



extern "C" void func_020ca430(const void* words, void* port, unsigned int length);

// USA: func_020c51c0
extern "C" ARM void func_020c51c0(int arg0) {
    *(int*)0x4000400 = 0x1a;
    func_020ca430((const void*)arg0, (void*)0x4000400, 9 * 4);
}
