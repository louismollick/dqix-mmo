#include <globaldefs.h>

#define REGION_OFFSET_0 0x77d3
#define REGION_OFFSET_1 0x77d4

// USA: func_ov000_0216872c
extern "C" ARM void func_ov000_0216872c(void* arg0, int arg1, int arg2) {
    *(unsigned char*)((char*)arg0 + REGION_OFFSET_0) = (unsigned char)arg1;
    *(unsigned char*)((char*)arg0 + REGION_OFFSET_1) = (unsigned char)arg2;
}
