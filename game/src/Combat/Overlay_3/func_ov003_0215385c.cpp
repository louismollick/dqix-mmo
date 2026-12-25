#include <globaldefs.h>

// USA: ResetVocationDisplayLoadStep_ov003_0215385c
extern "C" ARM void ResetVocationDisplayLoadStep_ov003_0215385c(void* vocationDisplay) {
    unsigned char state = *((unsigned char*)vocationDisplay + 0x5a);
    if (state == 0) {
        state = 0;
        *((unsigned char*)vocationDisplay + 0x5a) = state;
        *((unsigned char*)vocationDisplay + 0x5b) = state;
    }
}
