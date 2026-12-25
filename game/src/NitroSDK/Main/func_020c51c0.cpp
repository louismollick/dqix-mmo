#include <globaldefs.h>



extern "C" void func_020ca528(int values, void* port);

// USA: func_020c51c0
extern "C" ARM void func_020c51c0(int arg0) {
    *(int*)0x4000400 = 0x1a;
    func_020ca528(arg0, (void*)0x4000400);
}
