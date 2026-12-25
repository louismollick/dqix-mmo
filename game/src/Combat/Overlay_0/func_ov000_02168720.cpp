#include <globaldefs.h>

#define REGION_OFFSET_0 0x77ee


// USA: func_ov000_02168720
extern "C" ARM unsigned char func_ov000_02168720(char* arg0) {
    return *(unsigned char*)(arg0 + REGION_OFFSET_0);
}
