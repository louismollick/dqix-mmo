#include <globaldefs.h>


extern "C" void func_020c6914(int values, void* port);

// USA: func_020c5188
extern "C" ARM void func_020c5188(int arg0) {
    *(int*)0x4000400 = 0x17;
    func_020c6914(arg0, (void*)0x4000400);
}
