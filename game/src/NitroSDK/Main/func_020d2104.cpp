#include <globaldefs.h>

extern "C" void QueueSoundCommand_020d217c(int, int, int, int, int);

// USA: func_020d2104
extern "C" ARM void func_020d2104(int arg0, int arg1, int arg2, int arg3) {
    QueueSoundCommand_020d217c(0x19, arg0, arg1, arg2, arg3);
}
