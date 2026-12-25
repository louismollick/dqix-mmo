#include <globaldefs.h>

#define REGION_OFFSET_0 0x6e44
#define REGION_OFFSET_1 0x6e46
#define REGION_OFFSET_2 0x6e48

// USA: func_ov000_02163454
extern "C" ARM void func_ov000_02163454(void* arg0) {
    *(unsigned short*)((char*)arg0 + REGION_OFFSET_0) = 0;
    *(unsigned short*)((char*)arg0 + REGION_OFFSET_1) = 0;
    *(unsigned short*)((char*)arg0 + REGION_OFFSET_2) = 0;
}
