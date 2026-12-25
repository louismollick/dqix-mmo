#include <globaldefs.h>

extern "C" void QueueSoundCommand_020d217c(int, int, int, int, int);

// USA: func_020d1ee4
extern "C" ARM void func_020d1ee4(int arg0, int arg1, int arg2, int arg3) {
    QueueSoundCommand_020d217c(0xc, arg0, arg1, arg2, arg3);
}
