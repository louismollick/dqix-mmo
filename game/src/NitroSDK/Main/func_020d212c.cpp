#include <globaldefs.h>

extern "C" void QueueSoundCommand_020d217c(int, int, int, int, int);

// USA: func_020d212c
extern "C" ARM void func_020d212c(int arg0, int arg1, int arg2, int arg3) {
    QueueSoundCommand_020d217c(0x6, arg0, arg1, arg2, arg3);
}
