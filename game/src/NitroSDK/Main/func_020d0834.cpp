#include <globaldefs.h>

int AwaitCardReadManagerIdle(void);

// USA: AwaitCardReadManagerIdle_020d0834
extern "C" ARM int AwaitCardReadManagerIdle_020d0834(void) {
    return AwaitCardReadManagerIdle();
}
