#include <globaldefs.h>

extern "C" void QueueSoundCommand_020d217c(int, int, int, int, int);

// USA: func_020d20e4
extern "C" ARM void func_020d20e4(int arg0) {
    QueueSoundCommand_020d217c(0x17, arg0, 0, 0, 0);
}
