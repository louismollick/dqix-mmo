#include <globaldefs.h>
struct Mutex;
void UnlockMutex(Mutex*);

extern int gSoundDataMutex_02112754;

// USA: func_020d220c
extern "C" ARM void func_020d220c(void) {
    UnlockMutex((Mutex*)(&gSoundDataMutex_02112754));
}
