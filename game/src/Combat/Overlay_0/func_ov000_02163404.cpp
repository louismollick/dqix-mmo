#include <globaldefs.h>

#define REGION_OFFSET_0 0x5901
#define REGION_OFFSET_1 0x55f4

// USA: func_ov000_02163404
extern "C" ARM void func_ov000_02163404(void* arg0, unsigned char arg1) {
    *(unsigned char*)((char*)arg0 + REGION_OFFSET_0) = arg1;
    *(int*)((char*)arg0 + REGION_OFFSET_1) |= 0x8000;
}
