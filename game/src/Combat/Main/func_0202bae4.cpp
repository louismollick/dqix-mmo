#include <globaldefs.h>

// USA: GetFoundHostCount_0202bae4
extern "C" ARM int GetFoundHostCount_0202bae4(void* wireless) {
    return *(int*)((char*)wireless + 0xc);
}
