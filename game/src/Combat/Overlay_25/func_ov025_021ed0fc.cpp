#include <globaldefs.h>

// USA: IsResultDisplayListEmpty_ov025_021ed0fc
extern "C" ARM int IsResultDisplayListEmpty_ov025_021ed0fc(void* resultDisplays) {
    return *(unsigned char*)((char*)resultDisplays + 0x300) == 0;
}
