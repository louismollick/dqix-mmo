#include <globaldefs.h>

// USA: IsPanelShown_ov000_0217f5dc
extern "C" ARM unsigned char IsPanelShown_ov000_0217f5dc(void* panel) {
    return *(unsigned char*)((char*)panel + 0x445);
}
