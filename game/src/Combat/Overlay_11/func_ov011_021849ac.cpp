#include <globaldefs.h>

// USA: SetMenuFieldUnloadFlags_ov011_021849ac
extern "C" ARM void SetMenuFieldUnloadFlags_ov011_021849ac(void* menu, unsigned int flags) {
    *(unsigned int*)((char*)menu + 0x114) |= flags;
}
