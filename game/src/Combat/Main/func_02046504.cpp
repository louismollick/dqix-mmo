#include <globaldefs.h>

extern "C" void func_020464a4(char* arg0, char* arg1, int arg2);

enum { Enum_02046504_940 = 0x3ac };

// USA: func_02046504
extern "C" ARM void func_02046504(char* arg0, char* arg1) {
    func_020464a4(arg1, arg0 + Enum_02046504_940, 0x40);
}
