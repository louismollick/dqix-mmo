#include <globaldefs.h>
#define REGION_FIELD 0x11c

// USA: func_ov017_021bbbf8
extern "C" ARM void func_ov017_021bbbf8(void* arg0, unsigned short arg1) {
    *(unsigned short*)((char*)arg0 + REGION_FIELD) = arg1;
}
