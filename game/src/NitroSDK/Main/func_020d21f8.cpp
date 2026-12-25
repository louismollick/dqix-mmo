#include <globaldefs.h>

struct Mutex;
void LockMutex(Mutex*);
extern int gSoundDataMutex_02112754;

// USA: func_020d21f8
extern "C" ARM void func_020d21f8(void) {
    LockMutex((Mutex*)&gSoundDataMutex_02112754);
}
