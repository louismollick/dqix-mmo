#include <globaldefs.h>

#define FIELD_OFFSET 0x4331

// USA: func_ov017_0218d500
extern "C" ARM void func_ov017_0218d500(void* arg0) {
    *(unsigned char*)((char*)arg0 + FIELD_OFFSET) = 0;
}
