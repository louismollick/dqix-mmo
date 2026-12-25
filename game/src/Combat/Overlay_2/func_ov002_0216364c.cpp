#include <globaldefs.h>

// USA: IsMemberDead_ov002_0216364c
extern "C" ARM int IsMemberDead_ov002_0216364c(void* member) {
    int* status = *(int**)((char*)member + 0x130);
    return (*status & 1) != 0;
}
