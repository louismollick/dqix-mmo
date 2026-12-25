#include <globaldefs.h>

extern "C" void QueueSoundCommand_020d217c(int, int, int, int, int);

// USA: func_020d2154
extern "C" ARM void func_020d2154(int arg0, int arg1, int arg2, int arg3, int arg4) {
    QueueSoundCommand_020d217c(0x7, arg0 | (arg4 << 24), arg1, arg2, arg3);
}
