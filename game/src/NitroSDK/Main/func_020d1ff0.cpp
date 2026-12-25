#include <globaldefs.h>

extern "C" void QueueSoundCommand_020d217c(int, int, int, int, int);

// USA: func_020d1ff0
extern "C" ARM void func_020d1ff0(int arg0, int arg1, int arg2) {
    QueueSoundCommand_020d217c(0x14, arg0, arg1, arg2, 0);
}
