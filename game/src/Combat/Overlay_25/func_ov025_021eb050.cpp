#include <globaldefs.h>

// USA: GetBACTSkipLabel_ov025_021eb050
extern "C" ARM unsigned short GetBACTSkipLabel_ov025_021eb050(void* state) {
    return *(unsigned short*)((char*)state + 0x57c);
}
