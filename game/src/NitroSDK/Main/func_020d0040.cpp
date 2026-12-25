#include <globaldefs.h>

void LockCardReadManager(unsigned short, int);
typedef void (*Type_020d0040)(int, int);

// USA: LockSaveMemoryAccess_020d0040
extern "C" ARM void LockSaveMemoryAccess_020d0040(int lockOwnerID) {
    ((Type_020d0040)&LockCardReadManager)(lockOwnerID, 2);
}
