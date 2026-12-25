#include <globaldefs.h>

extern "C" void QueueSoundCommand_020d217c(int, int, int, int, int);

// USA: func_020d1e50
extern "C" ARM void func_020d1e50(int arg0, int arg1) {
    QueueSoundCommand_020d217c(4, arg0, arg1, 0, 0);
}
